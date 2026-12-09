// kpm2.c
// Header files
#include <LPC21xx.h>       // Include LPC2148 microcontroller register definitions
#include "type.h"          // Include user-defined data types
#include "defines.h"       // Include commonly used macros
#include "kpm_defines.h"   // Include keypad pin definitions
#include "lcd.h"           // Include LCD function declarations
#include "lcd_defines.h"   // Include LCD command definitions

/*
u8 kpmLUT[4][4]=
{
    {0,1,2,3},
    {4,5,6,7},
    {8,9,10,11},
    {12,13,14,15}
};
*/

// 4x4 keypad lookup table
u8 kpmLUT[4][4]=
{
    {'1','2','3','A'},  // First row keys
    {'4','5','6','B'},  // Second row keys
    {'7','8','9','C'},  // Third row keys
    {'*','0','=','D'}   // Fourth row keys
};

// Function to initialize keypad
void InitKPM(void)
{
    // Configure all row pins as output pins
    SETBIT(IODIR1,ROW0);
    SETBIT(IODIR1,ROW1);
    SETBIT(IODIR1,ROW2);
    SETBIT(IODIR1,ROW3);

    // All column lines are input pins
    // Input pins remain HIGH by default with suitable pull-ups
}

// Function to check the status of all columns
u8 ColScan(void)
{
    u8 t;  // Variable to store column status

    // Read all four column pins and perform AND operation
    t=READBIT(IOPIN1,COL0)&
      READBIT(IOPIN1,COL1)&
      READBIT(IOPIN1,COL2)&
      READBIT(IOPIN1,COL3);

    return t;  // Return column status
}

// Function to identify the pressed row
u8 RowCheck(void)
{
    u8 r;  // Variable to store row number

    // Ground the 0th row and keep other rows HIGH
    CLRBIT(IOPIN1,ROW0);
    SETBIT(IOPIN1,ROW1);
    SETBIT(IOPIN1,ROW2);
    SETBIT(IOPIN1,ROW3);

    // Check whether a key is pressed in the 0th row
    if(ColScan()==0)
    {
        r=0;          // Store row number
        goto last;    // Jump to last label
    }

    // Ground the 1st row and keep other rows HIGH
    SETBIT(IOPIN1,ROW0);
    CLRBIT(IOPIN1,ROW1);
    SETBIT(IOPIN1,ROW2);
    SETBIT(IOPIN1,ROW3);

    // Check whether a key is pressed in the 1st row
    if(ColScan()==0)
    {
        r=1;
        goto last;
    }

    // Ground the 2nd row and keep other rows HIGH
    SETBIT(IOPIN1,ROW0);
    SETBIT(IOPIN1,ROW1);
    CLRBIT(IOPIN1,ROW2);
    SETBIT(IOPIN1,ROW3);

    // Check whether a key is pressed in the 2nd row
    if(ColScan()==0)
    {
        r=2;
        goto last;
    }

    // Ground the 3rd row and keep other rows HIGH
    SETBIT(IOPIN1,ROW0);
    SETBIT(IOPIN1,ROW1);
    SETBIT(IOPIN1,ROW2);
    CLRBIT(IOPIN1,ROW3);

    // Check whether a key is pressed in the 3rd row
    if(ColScan()==0)
    {
        r=3;
    }

last:

    // Ground all row pins before returning
    CLRBIT(IOPIN1,ROW0);
    CLRBIT(IOPIN1,ROW1);
    CLRBIT(IOPIN1,ROW2);
    CLRBIT(IOPIN1,ROW3);

    return r;  // Return detected row number
}

// Function to identify the pressed column
u8 ColCheck(void)
{
    u8 c;  // Variable to store column number

    // Check whether column 0 is LOW
    if(READBIT(IOPIN1,COL0)==0)
        c=0;

    // Check whether column 1 is LOW
    else if(READBIT(IOPIN1,COL1)==0)
        c=1;

    // Check whether column 2 is LOW
    else if(READBIT(IOPIN1,COL2)==0)
        c=2;

    // Check whether column 3 is LOW
    else if(READBIT(IOPIN1,COL3)==0)
        c=3;

    return c;  // Return detected column number
}

// Function to scan and identify the pressed key
u8 KeyScan(void)
{
    u8 r,c,keyV;  // Variables for row, column and key value

    // Wait until any key is pressed
    while(ColScan());

    // Identify the row in which the key is pressed
    r=RowCheck();

    // Identify the column in which the key is pressed
    c=ColCheck();

    // Get the key value from the lookup table
    keyV=kpmLUT[r][c];

    // Wait until the key is released
    while(ColScan()==0);

    return keyV;  // Return the pressed key value
}

// Function to read a multi-digit number from keypad
u32 ReadNum(void)
{
    u32 keyV,sum=0,count=0;  // Initialize key, sum and digit count

    while(1)  // Repeat until a terminating key is pressed
    {
        keyV=KeyScan();  // Read the pressed key

        // Check whether the pressed key is a digit
        if((keyV>='0') && (keyV<='9'))
        {
            // Convert ASCII digit into number and add it to sum
            sum=(sum*10)+(keyV-'0');

            // Display the numeric value on LCD
            U32LCD(keyV-'0');

            count++;  // Increment digit count

            // Wait until key is released
            while(ColScan()==0);
        }
        else
        {
            // Check whether B key is pressed (Backspace)
            if(keyV=='B')
            {
                if(count>0)  // Check whether any digit exists
                {
                    sum/=10;  // Remove the last entered digit
                    count--;  // Decrement digit count

                    // Move cursor to the last digit position
                    CmdLCD(GOTO_LINE2_POS0+count);

                    // Erase the last displayed character
                    CharLCD(' ');

                    // Return cursor to the erased position
                    CmdLCD(GOTO_LINE2_POS0+count);
                }

                // Wait until key is released
                while(ColScan()==0);

                continue;  // Continue reading digits
            }

            // Check whether C key is pressed (Clear)
            if(keyV=='C')
            {
                sum=0;      // Reset stored number
                count=0;    // Reset digit count

                CmdLCD(CLEAR_LCD);  // Clear LCD display

                // Wait until key is released
                while(ColScan()==0);

                continue;  // Continue reading digits
            }

            // Wait until key is released
            while(ColScan()==0);

            break;  // Exit the loop for any other key
        }
    }

    return sum;  // Return the entered number
}

// Function to read a password using keypad
void ReadNum2(u8 *num,u8 *lastKey)
{
    u32 count=0;  // Initialize the number of entered digits

    while(1)  // Repeat until a terminating key is pressed
    {
        *lastKey=KeyScan();  // Read the pressed key

        // Check whether the key is a digit and maximum 4 digits are entered
        if(((*lastKey>='0')&&(*lastKey<='9'))
              && (count<4))
        {
            // Store the entered digit in the password array
            num[count]=*lastKey;

            // Move LCD cursor and increment count
            CmdLCD(GOTO_LINE2_POS0+count++);

            // Display '*' instead of the actual password digit
            CharLCD('*');

            // Wait until key is released
            while(ColScan()==0);
        }
        else
        {
            // Check whether C key is pressed (Clear password)
            if(*lastKey=='C')
            {
                count=0;          // Reset digit count
                num[0]='\0';      // Clear password string

                CmdLCD(CLEAR_LCD);  // Clear LCD

                // Display password entry message
                StrLCD("ENTER PASSWORD");

                // Move cursor to the second line
                CmdLCD(GOTO_LINE2_POS0);

                // Wait until key is released
                while(ColScan()==0);

                continue;  // Continue password entry
            }

            // Check whether B key is pressed (Backspace)
            if(*lastKey=='B')
            {
                if(count>0)  // Check whether a digit exists
                {
                    count--;       // Move to previous digit
                    num[count]='\0';  // Remove the last digit

                    // Move cursor to the last digit position
                    CmdLCD(GOTO_LINE2_POS0+count);

                    // Erase the last displayed character
                    CharLCD(' ');

                    // Return cursor to the erased position
                    CmdLCD(GOTO_LINE2_POS0+count);
                }

                // Wait until key is released
                while(ColScan()==0);

                continue;  // Continue password entry
            }

            // Wait until key is released
            while(ColScan()==0);

            break;  // Exit password entry loop
        }
    }
}
