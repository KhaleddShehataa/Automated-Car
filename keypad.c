/*
 * keypad.c
 *
 * Created: 8/17/2025 6:01:56 AM
 *  Author: DELL
 */ 
#include "keypad.h"

	
//Function always returning zero while no key is pressed,,and returns the character pressed on the keypad when pressed										
char is_key_pressed()
{
	while(1)
	{
		// Loop through the columns
		for (int col = 0; col < 4; col++)
		{
			// Set data direction for columns and activate a single column
			KEYPAD_DDR = KEYPAD_COL_MASK;
			KEYPAD_PORT = ~(1 << (col + 4));  // Shift to the correct column position
			
			// Check each row for a pressed key
			for (int row = 0; row < 4; row++)
			{
				// If a key is pressed in the current row
				if (!(KEYPAD_PIN & (1 << row)))
				{
					// Wait for key release
					while (!(KEYPAD_PIN & (1 << row)));
					// Return the corresponding character from the keypad matrix
					return keypad[row][col];
				}
			}
		}
		
	}
	return 0;  // This line should technically never be reached
}

// Function to scan the keypad and display on LCD
void keypad_display_pressed_char()
{
	char key = is_key_pressed();  // Read the pressed key
	if (key != 0)
	{
		// Display the pressed key on the LCD
		LCD_data(key);
	}
	
	return ;
}
