/*
 * LCD.c
 *
 * Created: 8/9/2025 12:16:24 PM
 *  Author: ASUS
 */
#include "LCD.h"

void LCD_command(unsigned char cmnd)
{
	if (cmnd & (1<<0))
	{
		PORTD |= (1<<1);
	}
	else
	{
		PORTD &= ~(1<<1);
	}
	if (cmnd & (1<<1))
	{
		PORTD |= (1<<2);
	}
	else
	{
		PORTD &= ~(1<<2);
	}
	if (cmnd & (1<<2))
	{
		PORTD |= (1<<3);
	}
	else
	{
		PORTD &= ~(1<<3);
	}
	if (cmnd & (1<<3))
	{
		PORTD |= (1<<4);
	}
	else
	{
		PORTD &= ~(1<<4);
	}
	if (cmnd & (1<<4))
	{
		PORTA |= (1<<4);
	}
	else
	{
		PORTA &= ~(1<<4);
	}
	if (cmnd & (1<<5))
	{
		PORTA |= (1<<5);
	}
	else
	{
		PORTA &= ~(1<<5);
	}
	if (cmnd & (1<<6))
	{
		PORTA |= (1<<6);
	}
	else
	{
		PORTA &= ~(1<<6);
	}
	if (cmnd & (1<<7))
	{
		PORTA |= (1<<7);
	}
	else
	{
		PORTA &= ~(1<<7);
	}
	LCD_CTRL_PORT &= ~(1 << RS_PIN); // RS = 0 for command
	LCD_CTRL_PORT &= ~(1 << RW_PIN); // RW = 0 for write
	LCD_CTRL_PORT |= (1 << E_PIN); // Enable high
	_delay_ms(1);
	LCD_CTRL_PORT &= ~(1 << E_PIN); // Enable low
	_delay_ms(1);
}

void LCD_data(unsigned char data)
{
	if (data & (1<<0))
	{
		PORTD |= (1<<1);
	}
	else
	{
		PORTD &= ~(1<<1);
	}
	if (data & (1<<1))
	{
		PORTD |= (1<<2);
	}
	else
	{
		PORTD &= ~(1<<2);
	}
	if (data & (1<<2))
	{
		PORTD |= (1<<3);
	}
	else
	{
		PORTD &= ~(1<<3);
	}
	if (data & (1<<3))
	{
		PORTD |= (1<<4);
	}
	else
	{
		PORTD &= ~(1<<4);
	}
	if (data & (1<<4))
	{
		PORTA |= (1<<4);
	}
	else
	{
		PORTA &= ~(1<<4);
	}
	if (data & (1<<5))
	{
		PORTA |= (1<<5);
	}
	else
	{
		PORTA &= ~(1<<5);
	}
	if (data & (1<<6))
	{
		PORTA |= (1<<6);
	}
	else
	{
		PORTA &= ~(1<<6);
	}
	if (data & (1<<7))
	{
		PORTA |= (1<<7);
	}
	else
	{
		PORTA &= ~(1<<7);
	}
	LCD_CTRL_PORT |= (1 << RS_PIN); // RS = 1 for data
	LCD_CTRL_PORT &= ~(1 << RW_PIN); // RW = 0 for write
	LCD_CTRL_PORT |= (1 << E_PIN); // Enable high
	_delay_ms(1);
	LCD_CTRL_PORT &= ~(1 << E_PIN); // Enable low
	_delay_ms(1);
}

void LCD_init()
{
	// Set data and control ports as outputs
	DDRD |= (1<<1) | (1<<2) | (1<<3) | (1<<4);   // Data port
	DDRA |= (1<<4) | (1<<5) | (1<<6) | (1<<7);   // Continue of data port
	DDRB |= (1 << RS_PIN) | (1 << RW_PIN) | (1 << E_PIN); // Control port
	_delay_ms(20); // LCD Power ON delay
	LCD_command(0x38); // 2 lines, 5x7 matrix
	LCD_command(0x0E); // Display on, cursor on
	LCD_command(0x01); // Clear display
	_delay_ms(2);
}

void LCD_display_string(const char *str)
{
	for (int i = 0; str[i] != '\0'; i++)
	{
		LCD_data(str[i]);//A--> N--> A--> S--> \0 BREAK
		_delay_ms(25);
	}
}
void LCD_display_char( const char *chr )

{
	LCD_data(chr);
}
