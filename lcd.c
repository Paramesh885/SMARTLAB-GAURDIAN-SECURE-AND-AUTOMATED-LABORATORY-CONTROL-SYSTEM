#include <LPC21xx.h>       // Includes LPC2148 register definitions.

#include "lcd_defines.h"   // Includes LCD commands and pin definitions.

#include "defines.h"      // Includes macros such as SETBIT and WRITEBYTE.

#include "type.h"         // Includes user-defined data types like u8, s8, u32.

#include "delay.h"        // Includes delay function declarations.


// Function to write an 8-bit byte to the LCD.
void WriteLCD(u8 byte)
{
    // Select write operation by making RW pin LOW.
    IOCLR0 = 1 << LCD_RW;

    // Place the given 8-bit data on LCD data pins D0 to D7.
    WRITEBYTE(IOPIN0, LCD_DATA, byte);

    // Make Enable pin HIGH to start the LCD operation.
    IOSET0 = 1 << LCD_EN;

    // Provide a small delay for the enable pulse.
    delay_us(1);

    // Make Enable pin LOW to latch the data into LCD.
    IOCLR0 = 1 << LCD_EN;

    // Wait for the LCD to complete the operation.
    delay_ms(2);
}


// Function to send a command to the LCD.
void CmdLCD(u8 cmd)
{
    // Select command register by making RS pin LOW.
    IOCLR0 = 1 << LCD_RS;

    // Send the command byte to the LCD.
    WriteLCD(cmd);
}


// Function to initialize the LCD.
void InitLCD(void)
{
    // Configure LCD data and control pins as GPIO outputs.

    // Configure 8 data pins P0.8 to P0.15 as output.
    // WRITEBYTE(IODIR0, LCD_DATA, 0xFF);

    // Configure RS pin as output.
    // SETBIT(IODIR0, LCD_RS);

    // Configure RW pin as output.
    // SETBIT(IODIR0, LCD_RW);

    // Configure Enable pin as output.
    // SETBIT(IODIR0, LCD_EN);

    // Configure all LCD data and control pins as outputs.
    IODIR0 |= (0xFF << LCD_DATA) | (1 << LCD_RS) |
              (1 << LCD_RW) | (1 << LCD_EN);

    // Wait for LCD power supply to stabilize.
    delay_ms(15);

    // Send initialization command to select 8-bit interface.
    CmdLCD(0x30);

    // Wait for LCD initialization.
    delay_ms(4);

    // Provide additional initialization delay.
    delay_us(100);

    // Send the 8-bit initialization command again.
    CmdLCD(0x30);

    // Provide a small delay.
    delay_us(100);

    // Send the 8-bit initialization command for the third time.
    CmdLCD(0x30);

    // Configure LCD in 8-bit mode with two display lines.
    CmdLCD(MODE_8BIT_2LINE);

    // Turn ON display and turn OFF cursor.
    CmdLCD(DSP_ON_CUR_OFF);

    // Clear all characters from the LCD.
    CmdLCD(CLEAR_LCD);

    // Set cursor movement direction to right.
    CmdLCD(SHIFT_CUR_RIGHT);
}


// Function to display a single character on the LCD.
void CharLCD(u8 asciiVal)
{
    // Select data register by making RS pin HIGH.
    IOSET0 = 1 << LCD_RS;

    // Send the character to the LCD.
    WriteLCD(asciiVal);
}


// Function to display a string on the LCD.
void StrLCD(s8 *s)
{
    // Continue until the null character '\0' is reached.
    while(*s)

        // Display the current character and move to the next character.
        CharLCD(*s++);
}


// Function to display an unsigned 32-bit integer.
void U32LCD(u32 n)
{
    // Declare index variable and an array to store digits.
    s32 i = 0;
    u8 a[10];

    // Check whether the number is zero.
    if(n == 0)
    {
        // Display character '0' on the LCD.
        CharLCD('0');
    }
    else
    {
        // Repeat until all digits are extracted.
        while(n > 0)
        {
            // Extract the last digit and convert it into ASCII.
            a[i++] = (n % 10) + 48;

            // Remove the last digit from the number.
            n /= 10;
        }

        // Reverse the extracted digits and display them in correct order.
        for(--i; i >= 0; i--)
        {
            // Display each digit on the LCD.
            CharLCD(a[i]);
        }
    }
}


// Function to display a signed 32-bit integer.
void S32LCD(s32 n)
{
    // Check whether the number is negative.
    if(n < 0)
    {
        // Display the minus sign.
        CharLCD('-');

        // Convert the negative number into positive.
        n = -n;
    }

    // Display the number using the unsigned integer function.
    U32LCD(n);
}


// Function to display a floating-point number.
void F32LCD(f32 fn, u8 nDP)
{
    // Declare variables for integer part and digit processing.
    u32 n, i;

    // Check whether the floating-point number is negative.
    if(fn < 0.0)
    {
        // Display the minus sign.
        CharLCD('-');

        // Convert the number into positive.
        fn = -fn;
    }

    // Extract the integer part of the floating-point number.
    n = fn;

    // Display the integer part.
    U32LCD(n);

    // Display the decimal point.
    CharLCD('.');

    // Repeat according to the required number of decimal places.
    for(i = 0; i < nDP; i++)
    {
        // Extract the fractional part and shift one decimal digit.
        fn = (fn - n) * 10;

        // Extract the next decimal digit.
        n = fn;

        // Convert the digit into ASCII and display it.
        CharLCD(n + 48);
    }
}


// Function to create custom characters in LCD CGRAM.
void BuildCGRAM(u8 *p, u8 nBytes)
{
    // Declare loop counter.
    u32 i;

    // Set LCD address to the beginning of CGRAM.
    CmdLCD(GOTO_CGRAM_START);

    // Select write operation.
    IOCLR0 = 1 << LCD_RW;

    // Select data register.
    IOSET0 = 1 << LCD_RS;

    // Repeat until all custom character bytes are written.
    for(i = 0; i < nBytes; i++)
    {
        // Write custom character pattern data into CGRAM.
        WriteLCD(p[i]);
    }

    // Return LCD cursor to the first position of DDRAM.
    CmdLCD(GOTO_LINE1_POS0);
}
