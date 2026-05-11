/*
 * keypad.h
 *
 * Created: 8/17/2025 6:02:12 AM
 *  Author: DELL
 */ 

#ifndef KEYPAD_H_
#define KEYPAD_H_

#include <avr/io.h>        // Include AVR input/output library for I/O operations
#include <util/delay.h>    // Include delay utility for timing functions
#include "LCD.h"           //Include LCD library to display characters on LCD

// Define the port, pin, and data direction register for the keypad

#define KEYPAD_PORT     PORTC   //keypad connected to PORTC
#define KEYPAD_PIN      PINC
#define KEYPAD_DDR      DDRC

// Define masks for rows and columns of the keypad
#define KEYPAD_ROW_MASK 0x0F    // Mask for rows (lower 4 bits)-----> PA0,PA1,PA2,PA3 for rows
#define KEYPAD_COL_MASK 0xF0    // Mask for columns (upper 4 bits)-----> PA4,PA5,PA6,PA7 for columns

// Define the keypad layout in a 4x4 matrix
static char keypad[4][4] = {
	{'1', '2', '3', 'A'},
	{'4', '5', '6', 'B'},
	{'7', '8', '9', 'C'},
	{'*', '0', '#', 'D'}
};

// Function to read the pressed key on the keypad
char is_key_pressed();

// Function to scan the keypad and return the pressed key
void keypad_display_pressed_char();



#endif /* KEYPAD_H_ */