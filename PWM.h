/*
 * PWM.h
 *
 * Created: 9/6/2025 4:39:51 PM
 *  Author: DELL
 */ 


#ifndef PWM_H_
#define PWM_H_

#include <avr/io.h>
#include <avr/delay.h>
#include <stdint.h>

// ----------Timer0 Prescaler Macros ---------
#define PWM0_PRESCALER_NONE    1   // clk/1
#define PWM0_PRESCALER_8       2   // clk/8
#define PWM0_PRESCALER_64      3   // clk/64
#define PWM0_PRESCALER_256     4   // clk/256
#define PWM0_PRESCALER_1024    5   // clk/1024

// ----------Timer2 Prescaler Macros ---------
#define PWM2_PRESCALER_NONE     1   // clk/1
#define PWM2_PRESCALER_8        2   // clk/8
#define PWM2_PRESCALER_32       3   // clk/32
#define PWM2_PRESCALER_64       4   // clk/64
#define PWM2_PRESCALER_128      5   // clk/128
#define PWM2_PRESCALER_256      6   // clk/256
#define PWM2_PRESCALER_1024     7   // clk/1024

//f_PWM = f_CPU / (prescaler * 256)

void PWM0_Init(uint8_t prescaler);
void PWM2_Init(uint8_t prescaler);

void PWM0_SetDuty(uint8_t duty);
void PWM2_SetDuty(uint8_t duty);

void PWM0_Duty_ValuePercentage(uint16_t min, uint16_t max, uint16_t value);
void PWM2_Duty_ValuePercentage(uint16_t min, uint16_t max, uint16_t value);





#endif /* PWM_H_ */