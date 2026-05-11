/*
 * DC_MOTOR.h
 *
 * Created: 9/7/2025 12:59:27 AM
 *  Author: DELL
 */ 


#ifndef DC_MOTOR_H_
#define DC_MOTOR_H_

#define MOTOR_A_DIR_RIGHT_PIN PB4
#define MOTOR_A_DIR_LEFT_PIN  PB5
#define MOTOR_B_DIR_RIGHT_PIN PB6
#define MOTOR_B_DIR_LEFT_PIN  PB7

#include <avr/io.h>
#include <avr/delay.h>

// ---------- Initialization ----------
void MotorA_Init(void);
void MotorB_Init(void);

// ---------- Choosing Direction ----------
void MotorA_MoveRight(void);
void MotorA_MoveLeft(void);
void MotorB_MoveRight(void);
void MotorB_MoveLeft(void);

// ---------- Stop Motor ----------
void MotorA_Stop(void);
void MotorB_Stop(void);




#endif /* DC_MOTOR_H_ */