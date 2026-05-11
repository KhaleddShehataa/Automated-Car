/*
 * PWM.c
 *
 * Created: 9/6/2025 4:40:06 PM
 *  Author: DELL
 */

#include "PWM.h"

// ---------- Initialization ----------
void PWM0_Init(uint8_t prescaler)
{
	// Set OC0 (PB3) as output
	DDRB |= (1 << PB3);

	// Set Fast PWM mode (WGM01:0 = 3)
	TCCR0 |= (1 << WGM00) | (1 << WGM01);

	// Set non-inverting mode (COM01:0 = 2)
	TCCR0 |= (1 << COM01);
	TCCR0 &= ~(1 << COM00);

	// Clear old prescaler bits, then set new one
	TCCR0 = (TCCR0 & 0xF8) | (prescaler & 0x07);
}

void PWM2_Init(uint8_t prescaler)
{
	// Set OC2 (PD7) as output
	DDRD |= (1 << PD7);

	// Set Fast PWM mode (WGM21:0 = 3)
	TCCR2 |= (1 << WGM20) | (1 << WGM21);

	// Set non-inverting mode (COM21:0 = 2)
	TCCR2 |= (1 << COM21);
	TCCR2 &= ~(1 << COM20);

	// Clear old prescaler bits, then set new one
	TCCR2 = (TCCR2 & 0xF8) | (prescaler & 0x07);
}




// ---------- Set Duty Cycle from % ----------
void PWM0_SetDuty(uint8_t duty)
{
	if (duty > 100) duty = 100;
	OCR0 = (duty * 255) / 100;   // map 0–100% into 0–255
}

void PWM2_SetDuty(uint8_t duty)
{
	if (duty > 100) duty = 100;
	OCR2 = (duty * 255) / 100;   // map 0–100% into 0–255
}




// ---------- Map Value into Duty Cycle ----------
void PWM0_Duty_ValuePercentage(uint16_t min, uint16_t max, uint16_t value)
{
	if (value <= min)
	{
		OCR0 = 0;  // 0%
	}
	else if (value >= max)
	{
		OCR0 = 255;  // 100%
	}
	else
	{
		uint32_t scaled = ((uint32_t)(value - min) * 255) / (max - min);
		OCR0 = (uint8_t)scaled;
	}
}

void PWM2_Duty_ValuePercentage(uint16_t min, uint16_t max, uint16_t value)
{
	if (value <= min)
	{
		OCR2 = 0;  // 0%
	}
	else if (value >= max)
	{
		OCR2 = 255;  // 100%
	}
	else
	{
		uint32_t scaled = ((uint32_t)(value - min) * 255) / (max - min);
		OCR2 = (uint8_t)scaled;
	}
}
