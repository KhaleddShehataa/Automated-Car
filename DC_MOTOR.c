/*
 * DC_MOTOR.c
 *
 * Created: 9/7/2025 12:59:49 AM
 *  Author: DELL
 */ 

#include "DC_MOTOR.h"
#include "PWM.h"


// ---------- Initialization ----------
void MotorA_Init(void)
{
	PWM0_Init(PWM0_PRESCALER_NONE);
	DDRB |= (1<<MOTOR_A_DIR_RIGHT_PIN) | (1<<MOTOR_A_DIR_LEFT_PIN);
}
void MotorB_Init(void)
{
	PWM2_Init(PWM2_PRESCALER_NONE);
	DDRB |= (1<<MOTOR_B_DIR_RIGHT_PIN) | (1<<MOTOR_B_DIR_LEFT_PIN);
}

// ---------- Choosing Direction ----------
void MotorA_MoveRight(void)
{
	PORTB |= (1<<MOTOR_A_DIR_RIGHT_PIN);
	PORTB &= ~(1<<MOTOR_A_DIR_LEFT_PIN);
}
void MotorA_MoveLeft(void)
{
	PORTB |= (1<<MOTOR_A_DIR_LEFT_PIN);
	PORTB &= ~(1<<MOTOR_A_DIR_RIGHT_PIN);
}

void MotorB_MoveRight(void)
{
	PORTB |= (1<<MOTOR_B_DIR_RIGHT_PIN);
	PORTB &= ~(1<<MOTOR_B_DIR_LEFT_PIN);
}
void MotorB_MoveLeft(void)
{
	PORTB |= (1<<MOTOR_B_DIR_LEFT_PIN);
	PORTB &= ~(1<<MOTOR_B_DIR_RIGHT_PIN);
}


// ---------- Stop Motor ----------
void MotorA_Stop(void)
{
	PORTB &= ~(1<<MOTOR_A_DIR_RIGHT_PIN);
	PORTB &= ~(1<<MOTOR_A_DIR_LEFT_PIN);
	PWM0_SetDuty(0);
}
void MotorB_Stop(void)
{
	PORTB &= ~(1<<MOTOR_B_DIR_RIGHT_PIN);
	PORTB &= ~(1<<MOTOR_B_DIR_LEFT_PIN);
	PWM2_SetDuty(0);
}
