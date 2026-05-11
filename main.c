// CPU clock frequency definition MUST come first!
#define F_CPU 8000000UL

#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdio.h>
#include <stdlib.h>

// Simple delay functions using NOP instructions
void delay_ms(uint16_t ms) {
	for (uint16_t i = 0; i < ms; i++) {
		for (volatile uint16_t j = 0; j < 2000; j++) {
			__asm__ __volatile__ ("nop");
		}
	}
}

void delay_us(uint16_t us) {
	for (uint16_t i = 0; i < us; i++) {
		for (volatile uint8_t j = 0; j < 2; j++) {
			__asm__ __volatile__ ("nop");
		}
	}
}

//========================================================================================
// ATMega32 Pin Mapping
//========================================================================================
#define enA_PIN     PB3  // Motor A Enable (PWM) - OC0
#define in1_PIN     PB4  // Motor A Direction 1
#define in2_PIN     PB5  // Motor A Direction 2

#define enB_PIN     PD7  // Motor B Enable (PWM) - OC2
#define in3_PIN     PB6  // Motor B Direction 1
#define in4_PIN     PB7  // Motor B Direction 2

#define L_S_PIN     PA0  // Left IR Sensor
#define R_S_PIN     PA1  // Right IR Sensor

#define echo_PIN    PD6  // Ultrasonic Echo
#define trigger_PIN PD0  // Ultrasonic Trigger

#define LED_PIN     PD5  // Emergency LED indicator

// LCD Control Pins
#define LCD_CTRL_PORT PORTB
#define RS_PIN PB0
#define RW_PIN PB1
#define E_PIN PB2

// Keypad Definitions
#define KEYPAD_PORT PORTC
#define KEYPAD_PIN PINC
#define KEYPAD_DDR DDRC

// Obstacle detection threshold in cm
#define OBSTACLE_THRESHOLD 15
#define OBSTACLE_HYSTERESIS 5
#define EMERGENCY_STOP_DISTANCE 50  // Stop if obstacle is closer than 50 cm

// Keypad layout
static char keypad[4][4] = {
	{'1', '2', '3', 'A'},
	{'4', '5', '6', 'B'},
	{'7', '8', '9', 'C'},
	{'*', '0', '#', 'D'}
};

// Function prototypes
void setup(void);
void loop(void);
void set_motors(uint8_t left_dir, uint8_t right_dir);
uint16_t ultrasonic_read(void);
char is_key_pressed(void);
void LCD_command(unsigned char cmnd);
void LCD_data(unsigned char data);
void LCD_init(void);
void LCD_display_string(const char *str);
void LCD_display_char(char chr);
uint8_t get_speed_from_keypad(void);
void update_lcd_display(void);
void simple_obstacle_avoidance(void);

// Global variables
volatile uint16_t distance_F = 0;
uint8_t motor_speed = 200;
uint8_t speed_percentage = 78;
volatile uint16_t timer1_millis = 0;
volatile uint8_t update_display_flag = 0;
volatile uint8_t update_ultrasonic_flag = 0;
volatile uint8_t emergency_stop_active = 0;  // Flag for emergency stop state

// Timer1 Compare Match Interrupt for millisecond counting
ISR(TIMER1_COMPA_vect) {
	static uint16_t display_counter = 0;
	static uint16_t ultrasonic_counter = 0;
	
	timer1_millis++;
	
	// Update display every 200ms
	if (++display_counter >= 200) {
		display_counter = 0;
		update_display_flag = 1;
	}
	
	// Update ultrasonic every 50ms
	if (++ultrasonic_counter >= 50) {
		ultrasonic_counter = 0;
		update_ultrasonic_flag = 1;
	}
}

// LCD Functions with proper timing
void LCD_command(unsigned char cmnd) {
	// Set data pins
	PORTA = (PORTA & 0x0F) | (cmnd & 0xF0);
	PORTD = (PORTD & 0xE1) | ((cmnd & 0x0F) << 1);
	
	LCD_CTRL_PORT &= ~((1 << RS_PIN) | (1 << RW_PIN));
	LCD_CTRL_PORT |= (1 << E_PIN);
	delay_us(1);
	LCD_CTRL_PORT &= ~(1 << E_PIN);
	delay_us(40); // Most commands need 40us
}

void LCD_data(unsigned char data) {
	// Set data pins
	PORTA = (PORTA & 0x0F) | (data & 0xF0);
	PORTD = (PORTD & 0xE1) | ((data & 0x0F) << 1);
	
	LCD_CTRL_PORT &= ~(1 << RW_PIN);
	LCD_CTRL_PORT |= (1 << RS_PIN) | (1 << E_PIN);
	delay_us(1);
	LCD_CTRL_PORT &= ~(1 << E_PIN);
	delay_us(40); // Most data writes need 40us
}

void LCD_init() {
	// Set data and control ports as outputs
	DDRD |= (1<<1) | (1<<2) | (1<<3) | (1<<4);
	DDRA |= (1<<4) | (1<<5) | (1<<6) | (1<<7);
	DDRB |= (1 << RS_PIN) | (1 << RW_PIN) | (1 << E_PIN);
	
	// Wait for LCD to power up (15ms+)
	delay_ms(20);
	
	// Initialization sequence
	LCD_command(0x38); // Function set: 8-bit, 2 lines, 5x8 dots
	delay_ms(5);
	LCD_command(0x38); // Function set: 8-bit, 2 lines, 5x8 dots
	delay_us(100);
	LCD_command(0x38); // Function set: 8-bit, 2 lines, 5x8 dots
	delay_us(100);
	
	LCD_command(0x38); // Function set: 8-bit, 2 lines, 5x8 dots
	LCD_command(0x0C); // Display on, cursor off
	LCD_command(0x01); // Clear display
	delay_ms(2);       // Clear display needs 1.52ms
	LCD_command(0x06); // Entry mode set: increment, no shift
}

void LCD_display_string(const char *str) {
	for (int i = 0; str[i] != '\0'; i++) {
		LCD_data(str[i]);
		delay_us(40);
	}
}

// Keypad Functions
char is_key_pressed() {
	for (int col = 0; col < 4; col++) {
		KEYPAD_DDR = 0xF0;
		KEYPAD_PORT = ~(1 << (col + 4));
		
		delay_us(10); // Short delay for stabilization
		
		for (int row = 0; row < 4; row++) {
			if (!(KEYPAD_PIN & (1 << row))) {
				delay_ms(20); // Debounce
				if (!(KEYPAD_PIN & (1 << row))) {
					// Wait for key release
					while (!(KEYPAD_PIN & (1 << row)));
					return keypad[row][col];
				}
			}
		}
	}
	return 0;
}

uint8_t get_speed_from_keypad(void) {
	char string_speed[4] = {0};
	uint8_t counter = 0;
	uint16_t speed = 999;
	
	LCD_command(0x01);
	delay_ms(2);
	LCD_command(0x80);
	LCD_display_string("Enter Speed %:");
	LCD_command(0xC0);
	LCD_display_string("(30-85): ");
	LCD_command(0xC9);
	LCD_command(0x0E); // Cursor on
	
	while (1) {
		char temp = is_key_pressed();
		if (temp) {
			if (temp == '*' && counter > 0) {
				string_speed[counter] = '\0';
				speed = atoi(string_speed);
				break;
				} else if (temp == '#' && counter > 0) {
				LCD_command(0x10);
				LCD_data(' ');
				LCD_command(0x10);
				counter--;
				} else if (temp >= '0' && temp <= '9' && counter < 2) {
				string_speed[counter] = temp;
				counter++;
				LCD_data(temp);
			}
		}
	}
	
	LCD_command(0x0C); // Cursor off
	
	if (speed < 1) speed = 1;
	if (speed > 99) speed = 99;
	
	return speed;
}

// Robot Control Functions
void setup(void) {
	// Configure I/O pins
	DDRA &= ~((1 << L_S_PIN) | (1 << R_S_PIN));
	DDRD &= ~(1 << echo_PIN);
	DDRB |= (1 << in1_PIN) | (1 << in2_PIN) | (1 << in3_PIN) | (1 << in4_PIN) | (1 << enA_PIN);
	DDRD |= (1 << enB_PIN) | (1 << trigger_PIN) | (1 << LED_PIN); // Added LED_PIN as output
	KEYPAD_DDR = 0xF0;
	KEYPAD_PORT = 0xFF;

	// Initialize LED pin
	PORTD &= ~(1 << LED_PIN);  // Start with LED off

	// Initialize LCD
	LCD_init();
	
	// Display welcome message
	LCD_command(0x80);
	LCD_display_string("   Welcome to   ");
	LCD_command(0xC0);
	LCD_display_string("  Team1's CAR!  ");
	delay_ms(2000);
	
	// Get speed from keypad
	speed_percentage = get_speed_from_keypad();
	motor_speed = (speed_percentage * 255) / 100;

	// Initialize Timer0 for PWM on Motor A
	TCCR0 = (1 << WGM01) | (1 << WGM00) | (1 << COM01) | (1 << CS01) | (1 << CS00);
	OCR0 = motor_speed;

	// Initialize Timer2 for PWM on Motor B
	TCCR2 = (1 << WGM21) | (1 << WGM20) | (1 << COM21) | (1 << CS22);
	OCR2 = motor_speed;

	// Initialize Timer1 for timing (1ms interrupts)
	TCCR1A = 0;
	TCCR1B = (1 << WGM12) | (1 << CS11) | (1 << CS10); // CTC mode, prescaler 64
	OCR1A = 124; // 1ms at 8MHz: (8000000/64)/1000 - 1 = 124
	TIMSK = (1 << OCIE1A);

	// Enable global interrupts
	sei();

	// Initial distance reading
	distance_F = ultrasonic_read();
}

void loop(void) {
	static uint8_t last_left_state = 1, last_right_state = 1;
	
	// Read IR sensors with INVERTED logic
	// Now 1 means WHITE line detected, 0 means BLACK surface (path)
	uint8_t left_state = (PINA & (1 << L_S_PIN)) ? 0 : 1;
	uint8_t right_state = (PINA & (1 << R_S_PIN)) ? 0 : 1;

	// Update LCD display if flag is set
	if (update_display_flag) {
		update_display_flag = 0;
		update_lcd_display();
	}
	
	// Update ultrasonic if flag is set
	if (update_ultrasonic_flag) {
		update_ultrasonic_flag = 0;
		distance_F = ultrasonic_read();
	}
	
	// Emergency stop if obstacle is too close (less than 50 cm)
	if (distance_F < EMERGENCY_STOP_DISTANCE) {
		set_motors(0, 0);  // Stop both motors
		PORTD |= (1 << LED_PIN);  // Turn on emergency LED
		emergency_stop_active = 1;
		
		// Display emergency stop message
		LCD_command(0x80);
		LCD_display_string("EMERGENCY STOP! ");
		LCD_command(0xC0);
		char buffer[17];
		snprintf(buffer, sizeof(buffer), "Dist:%3dcm < 50cm", distance_F);
		LCD_display_string(buffer);
		
		// Don't return - continue to check if obstacle is removed
		} else {
		// If we were in emergency stop and now the obstacle is gone
		if (emergency_stop_active) {
			emergency_stop_active = 0;
			PORTD &= ~(1 << LED_PIN);  // Turn off emergency LED
			
			// Force sensor state change to trigger motor control
			last_left_state = !left_state;
			last_right_state = !right_state;
			} else {
			PORTD &= ~(1 << LED_PIN);  // Ensure LED is off when no emergency
		}
	}
	
	// If in emergency stop, skip line following logic
	if (emergency_stop_active) {
		return;
	}
	
	// Process sensor changes with INVERTED logic
	if (left_state != last_left_state || right_state != last_right_state) {
		last_left_state = left_state;
		last_right_state = right_state;
		
		// Both sensors see BLACK (on path) - move forward if no obstacle
		if (!left_state && !right_state) {
			if (distance_F > OBSTACLE_THRESHOLD + OBSTACLE_HYSTERESIS) {
				set_motors(1, 1);
				} else {
				simple_obstacle_avoidance();
			}
		}
		// Left sensor sees WHITE (off path) - turn right
		else if (left_state && !right_state) {
			set_motors(1, 0);
		}
		// Right sensor sees WHITE (off path) - turn left
		else if (!left_state && right_state) {
			set_motors(0, 1);
		}
		// Both sensors see WHITE (intersection/cross) - stop
		else {
			set_motors(0, 0);
		}
	}
}

void update_lcd_display(void) {
	char buffer[17];
	
	// Line 1: Speed and distance
	LCD_command(0x80);
	snprintf(buffer, sizeof(buffer), "Sp:%3d%% Dist:%3d", speed_percentage, distance_F);
	LCD_display_string(buffer);
	
	// Line 2: Sensor status with INVERTED logic
	LCD_command(0xC0);
	uint8_t left_ir = (PINA & (1 << L_S_PIN)) ? 0 : 1;  // 1 when white
	uint8_t right_ir = (PINA & (1 << R_S_PIN)) ? 0 : 1; // 1 when white
	const char* mode = emergency_stop_active ? "EMERG STOP" : "LineFollow";
	snprintf(buffer, sizeof(buffer), "L:%d R:%d %s", left_ir, right_ir, mode);
	LCD_display_string(buffer);
}

void set_motors(uint8_t left_dir, uint8_t right_dir) {
	// Left motor control
	if (left_dir == 1) { // Forward
		PORTB &= ~(1 << in1_PIN);
		PORTB |= (1 << in2_PIN);
		} else if (left_dir == 2) { // Reverse
		PORTB |= (1 << in1_PIN);
		PORTB &= ~(1 << in2_PIN);
		} else { // Stop
		PORTB &= ~((1 << in1_PIN) | (1 << in2_PIN));
	}
	
	// Right motor control
	if (right_dir == 1) { // Forward
		PORTB |= (1 << in3_PIN);
		PORTB &= ~(1 << in4_PIN);
		} else if (right_dir == 2) { // Reverse
		PORTB &= ~(1 << in3_PIN);
		PORTB |= (1 << in4_PIN);
		} else { // Stop
		PORTB &= ~((1 << in3_PIN) | (1 << in4_PIN));
	}
}

uint16_t ultrasonic_read(void) {
	// Send trigger pulse
	PORTD &= ~(1 << trigger_PIN);
	delay_us(2);
	PORTD |= (1 << trigger_PIN);
	delay_us(10);
	PORTD &= ~(1 << trigger_PIN);

	// Wait for echo pulse to start
	uint16_t timeout = 0;
	while (!(PIND & (1 << echo_PIN))) {
		if (timeout++ > 10000) return 0;
		delay_us(1);
	}
	
	// Measure pulse duration
	uint16_t pulse_duration = 0;
	
	// Use Timer1 for accurate measurement
	uint8_t sreg = SREG;
	cli();
	
	TCCR1B = 0;
	TCNT1 = 0;
	TCCR1B = (1 << CS11); // Prescaler 8
	
	// Wait for echo to go low
	while (PIND & (1 << echo_PIN)) {
		if (TCNT1 > 23500) break;
	}
	
	pulse_duration = TCNT1;
	
	// Restore Timer1 settings
	TCCR1B = 0;
	TCCR1B = (1 << WGM12) | (1 << CS11) | (1 << CS10);
	SREG = sreg;
	
	return pulse_duration / 59;
}

void simple_obstacle_avoidance(void) {
	// Stop first
	set_motors(0, 0);
	delay_ms(500);
	
	// Back up slightly
	set_motors(2, 2);
	delay_ms(300);
	
	// Turn right
	set_motors(1, 0);
	delay_ms(500);
	
	// Continue forward
	set_motors(1, 1);
}

int main(void)
{
	DDRA |= (1<<2) | (1<<3);
	PORTA |= (1<<2) | (1<<3);
	setup();
	while (1) {
		loop();
	}
	return 0;
}