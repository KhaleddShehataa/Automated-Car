/*
 * ADC.h
 *
 * Created: 9/6/2025 3:26:05 AM
 *  Author: DELL
 */ 


#ifndef ADC_H_
#define ADC_H_

#include <avr/io.h>
#include <avr/delay.h>
#include <stdint.h>

typedef unsigned char u8;

#define ADC_PRESCALER_MASK 0x07
#define ADC_REFERENCE_MASK 0xC0


// ---------- Prescaler options ----------
typedef enum {
	ADC_PRESCALER_2 = 1,
	ADC_PRESCALER_4 = 2,
	ADC_PRESCALER_8 = 3,
	ADC_PRESCALER_16 = 4,
	ADC_PRESCALER_32 = 5,
	ADC_PRESCALER_64 = 6,
	ADC_PRESCALER_128 = 7
} adc_prescaler_t;


// ---------- Reference Voltage options ----------
typedef enum {
	ADC_REFERENCE_AREF = 0,                               //Uses external AREF pin
	ADC_REFERENCE_AVCC = (1 << REFS0),                    //Uses AVCC (5V typically) with 100nF cap  between AREF and GND for noise reduction
	ADC_REFERENCE_INTERNAL = (1 << REFS1) | (1 << REFS0)  //Uses internal 2.56V ref  with 100nF cap  between AREF and GND for noise reduction
} adc_reference_t;



// ---------- ADC Channel Selection (MUX values) ----------
// -------------------- Single Ended Inputs --------------------
#define ADC_CH0            0x00    // ADC0
#define ADC_CH1            0x01    // ADC1
#define ADC_CH2            0x02    // ADC2
#define ADC_CH3            0x03    // ADC3
#define ADC_CH4            0x04    // ADC4
#define ADC_CH5            0x05    // ADC5
#define ADC_CH6            0x06    // ADC6
#define ADC_CH7            0x07    // ADC7

// -------------------- Differential Inputs (Gain = 10x) --------------------
#define ADC_DIFF_0_0_10x   0x08    // ADC0 - ADC0, 10x
#define ADC_DIFF_1_0_10x   0x09    // ADC1 - ADC0, 10x
#define ADC_DIFF_2_2_10x   0x0C    // ADC2 - ADC2, 10x
#define ADC_DIFF_3_2_10x   0x0D    // ADC3 - ADC2, 10x

// -------------------- Differential Inputs (Gain = 200x) --------------------
#define ADC_DIFF_0_1_200x  0x0A    // ADC0 - ADC1, 200x
#define ADC_DIFF_1_1_200x  0x0B    // ADC1 - ADC1, 200x
#define ADC_DIFF_2_3_200x  0x0E    // ADC2 - ADC3, 200x
#define ADC_DIFF_3_3_200x  0x0F    // ADC3 - ADC3, 200x

// -------------------- Differential Inputs (Gain = 1x) --------------------
#define ADC_DIFF_0_1_1x    0x10    // ADC0 - ADC1, 1x
#define ADC_DIFF_1_1_1x    0x11    // ADC1 - ADC1, 1x
#define ADC_DIFF_2_1_1x    0x12    // ADC2 - ADC1, 1x
#define ADC_DIFF_3_1_1x    0x13    // ADC3 - ADC1, 1x
#define ADC_DIFF_4_1_1x    0x14    // ADC4 - ADC1, 1x
#define ADC_DIFF_5_1_1x    0x15    // ADC5 - ADC1, 1x
#define ADC_DIFF_6_1_1x    0x16    // ADC6 - ADC1, 1x
#define ADC_DIFF_7_1_1x    0x17    // ADC7 - ADC1, 1x
#define ADC_DIFF_0_2_1x    0x18    // ADC0 - ADC2, 1x
#define ADC_DIFF_1_2_1x    0x19    // ADC1 - ADC2, 1x
#define ADC_DIFF_2_2_1x    0x1A    // ADC2 - ADC2, 1x
#define ADC_DIFF_3_2_1x    0x1B    // ADC3 - ADC2, 1x
#define ADC_DIFF_4_2_1x    0x1C    // ADC4 - ADC2, 1x
#define ADC_DIFF_5_2_1x    0x1D    // ADC5 - ADC2, 1x

// -------------------- Special Single Ended --------------------
#define ADC_CH1_22V        0x1E    // 1.22V (VBG)
#define ADC_CH0_GND        0x1F    // 0V (GND)





void ADC_Init(adc_reference_t reference, adc_prescaler_t prescaler);
uint16_t ADC_Read_digital(uint8_t channel);
uint16_t ADC_Read_analog_millivolts(uint16_t digital_value);



#endif /* ADC_H_ */