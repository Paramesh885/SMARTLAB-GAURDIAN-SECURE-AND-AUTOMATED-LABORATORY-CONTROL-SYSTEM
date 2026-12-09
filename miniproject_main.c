// Include keypad function declarations
#include "kpm.h"

// Include LPC2148 microcontroller register definitions
#include <LPC21xx.h>

// Include string handling functions
#include "string.h"

// Include user-defined data type definitions
#include "type.h"

// Include general definitions
#include "defines.h"

// Include LCD command definitions
#include "lcd_defines.h"

// Include LCD function declarations
#include "lcd.h"

// Include keypad definitions
#include "kpm_defines.h"

// Include RTC definitions
#include "rtc_defines.h"

// Include delay function declarations
#include "delay.h"

// Include external interrupt function declarations
#include "interrupt.h"

// Include TSOP IR receiver function declarations
#include "tsop.h"

// Global variables to store RTC hours, minutes and seconds
s32 hour, min, sec;

// Define laboratory opening time, closing time and RTC flag
u32 opentime=2, closetime=7, rtc_flag=0;

// Variables to store received RC5 address, command and toggle bit
u32 address, command, toggle;

// Variables to store previous RC5 values and previous key status
u32 last_address, last_command, last_toggle, previous_key_valid;

// External variables used for menu and emergency operations
extern u32 menu_flag, emer_flag;

// Main function execution starts here
main()
{
    // Declare password array and variable to store the last pressed key
    u8 pwd[5]={0};
    u8 lastKey;

    // Initialize the keypad
    InitKPM();

    // Initialize the LCD
    InitLCD();

    // Initialize the Real-Time Clock
    RTC_Init();

    // Enable external interrupt 0
    enable_eint0();

    // Enable external interrupt 1
    enable_eint1();

    // Configure DEVICE1 and DEVICE2 pins as output pins
    IODIR0|=((1<<DEVICE1)|(1<<DEVICE2));

    // Execute the password authentication continuously until correct password
    while(1)
    {
        // Clear the LCD display
        CmdLCD(CLEAR_LCD);

        // Display password entry message
        StrLCD("enter password");

        // Move LCD cursor to the second line, first position
        CmdLCD(GOTO_LINE2_POS0);

        // Read the password entered through the keypad
        ReadNum2(pwd,&lastKey);

        // Compare the entered password with the predefined password
        if(strcmp((char*)pwd,"1234")==0)
        {
            // Clear the LCD display
            CmdLCD(CLEAR_LCD);

            // Display password matched message
            StrLCD("PWD MATCH");

            // Wait for 2 seconds
            delay_s(2);

            // Exit the password authentication loop
            break;
        }
        else
        {
            // Clear the LCD display
            CmdLCD(CLEAR_LCD);

            // Display password failure message
            StrLCD("PWD FAIL");

            // Wait for 1 second
            delay_s(1);
        }
    }

    // Set the RTC time to 2 hours, 30 minutes and 0 seconds
    SetRTCTimeInfo(2,30,0);

    // Clear the LCD display
    CmdLCD(CLEAR_LCD);

    // Label used to return to RTC monitoring section
GOTO:

    // Reset RTC flag to zero
    rtc_flag=0;

    // Continuously monitor RTC and laboratory status
    while(1)
    {
        // Read current hours, minutes and seconds from RTC
        GetRTCTimeInfo(&hour,&min,&sec);

        // Move LCD cursor to the first line
        CmdLCD(GOTO_LINE1_POS0);

        // Display current RTC time on LCD
        DisplayRTCTime(hour,min,sec);

        // Check whether current hour is within laboratory working hours
        if((HOUR>=opentime)&&(HOUR<closetime))
        {
            // Move LCD cursor to the second line
            CmdLCD(GOTO_LINE2_POS0);

            // Display laboratory open status
            StrLCD("Lab OPEN");

            // Wait for 1 second
            delay_s(1);
        }
        else
        {
            // Move LCD cursor to the second line
            CmdLCD(GOTO_LINE2_POS0);

            // Display laboratory closed status
            StrLCD("lab CLOSED");
        }

        // Continue monitoring until menu or emergency interrupt occurs
        while((menu_flag!=1)&&(emer_flag!=1))
        {
            // Check whether RTC display mode is active
            if(rtc_flag==0)
            {
                // Read the current RTC time
                GetRTCTimeInfo(&hour,&min,&sec);

                // Move LCD cursor to the first line
                CmdLCD(GOTO_LINE1_POS0);

                // Display updated RTC time
                DisplayRTCTime(hour,min,sec);
            }

            // Check whether an RC5 command is received from IR remote
            if((readrc5(&address,&command,&toggle)))
            {
                // Set RTC flag to indicate IR command processing
                rtc_flag=1;

                // Check the received IR remote command
                switch(command)
                {
                    // Command 1: Turn ON Device 1
                    case 1:

                        // Set DEVICE1 output pin HIGH
                        IOSET0=1<<DEVICE1;

                        // Clear the LCD display
                        CmdLCD(CLEAR_LCD);

                        // Display Device 1 ON status
                        StrLCD("D1:ON");

                        // Exit switch statement
                        break;

                    // Command 2: Turn OFF Device 1
                    case 2:

                        // Set DEVICE1 output pin LOW
                        IOCLR0=1<<DEVICE1;

                        // Clear the LCD display
                        CmdLCD(CLEAR_LCD);

                        // Display Device 1 OFF status
                        StrLCD("D1:OFF");

                        // Exit switch statement
                        break;

                    // Command 3: Turn ON Device 2
                    case 3:

                        // Set DEVICE2 output pin HIGH
                        IOSET0=1<<DEVICE2;

                        // Clear the LCD display
                        CmdLCD(CLEAR_LCD);

                        // Display Device 2 ON status
                        StrLCD("D2:ON");

                        // Exit switch statement
                        break;

                    // Command 4: Turn OFF Device 2
                    case 4:

                        // Set DEVICE2 output pin LOW
                        IOCLR0=1<<DEVICE2;

                        // Clear the LCD display
                        CmdLCD(CLEAR_LCD);

                        // Display Device 2 OFF status
                        StrLCD("D2:OFF");

                        // Exit switch statement
                        break;

                    // Execute when an unsupported command is received
                    default:

                        // Exit switch statement without performing any operation
                        break;
                }
            }
        }

        // Check whether menu interrupt has occurred
        if(menu_flag==1)
        {
            // Reset menu flag
            menu_flag=0;

            // Clear the LCD display
            CmdLCD(CLEAR_LCD);

            // Call the main menu function
            Main_Menu();

            // Clear the LCD display after returning from menu
            CmdLCD(CLEAR_LCD);

            // Return to RTC monitoring section
            goto GOTO;
        }

        // Check whether emergency interrupt has occurred
        else if(emer_flag==1)
        {
            // Reset emergency flag
            emer_flag=0;

            // Clear the LCD display
            CmdLCD(CLEAR_LCD);

            // Check whether menu interrupt is active
            if(menu_flag==1)

                // Continue the outer while loop
                continue;

            // Call the emergency operation function
            emergency_mode();

            // Check whether menu interrupt occurred during emergency mode
            if(menu_flag==1)

                // Continue the outer while loop
                continue;

            // Return to RTC monitoring section
            goto GOTO;
        }
    }
}
