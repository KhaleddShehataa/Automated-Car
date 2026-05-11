/*
 * ADC.c
 *
 * Created: 9/6/2025 3:26:19 AM
 *  Author: DELL
 */ 

#include "adc.h"

void ADC_Init(adc_reference_t reference, adc_prescaler_t prescaler)
{
	// Set reference voltage and left adjust result (if needed)
	ADMUX = (ADMUX & ~ADC_REFERENCE_MASK) | reference;
	
	// Set prescaler and enable ADC
	ADCSRA = (ADCSRA & ~ADC_PRESCALER_MASK) | prescaler | (1 << ADEN);
}

uint16_t ADC_Read_digital(uint8_t channel)
{
	// Select channel (0-7 for single-ended, other values for differential)
	ADMUX = (ADMUX & 0xE0) | (channel & 0x1F);
	
	// Start conversion
	ADCSRA |= (1 << ADSC);
	
	// Wait for conversion to complete
	while (ADCSRA & (1 << ADSC));
	
	// Read result (read ADCL first, then ADCH)
	uint8_t low = ADCL;
	uint16_t result = (ADCH << 8) | low;
	
	return result;
}

uint16_t ADC_Read_analog_millivolts(uint16_t digital_value)
{
	// Using integer math to avoid floating point operations
	// (digital_value * 5000) / 1023
	return (uint32_t)digital_value * 5000 / 1024;
}