/*
 * INTERRUPT_FUNCTION.c
 * Contains RTC editing, laboratory device timing configuration,
 * main menu handling and emergency operation functions.
 */
//main_menu
// Include the required header file.
#include<lpc21xx.h>
// Include the required header file.
#include "type.h"

// Include the required header file.
#include "rtc_defines.h"

// Include the required header file.
#include "kpm.h"

// Include the required header file.
#include "lcd.h"

// Include the required header file.
#include "lcd_defines.h"

// Include the required header file.
#include "delay.h"

// Include the required header file.
#include "interrupt.h"





// Stores the key pressed by the user.
// Declare a variable or function parameter with the specified data type.
s8 ch;

// Opening and closing times are defined in another source file.
// Declare a variable defined in another source file.
extern s32 opentime;

// Declare a variable defined in another source file.
extern s32 closetime;

// Stores the option selected from the main menu.
// Declare a variable or function parameter with the specified data type.
u8 choice;


// Displays the RTC menu and allows the user to modify time and date fields.
// Define a function with this name and parameter list.
void Edit_RTC(void)

// Perform this statement as part of the current operation.
{

	// Declare a variable or function parameter with the specified data type.
	u32 hour,min,sec,date,month,year,day;

    // Repeat the following statements while this condition is true.
    while(1)

    // Perform this statement as part of the current operation.
    {

        // Clear the LCD display.
        CmdLCD(CLEAR_LCD);

        // Move the LCD cursor to the first row, first position.
        CmdLCD(GOTO_LINE1_POS0);

        // Display the given string on the LCD.
        StrLCD("1.H2.M3.S4.Dt");


        // Move the LCD cursor to the second row, first position.
        CmdLCD(GOTO_LINE2_POS0);

        // Display the given string on the LCD.
        StrLCD("5.Mon6.Y7.Dy8.E");


        // Read the user's selection from the keypad.
        // Read the selected device-time option.
    // Read a key pressed on the keypad.
    ch=KeyScan();


       // Edit Hour 

       // Option 1: change the RTC hour.
       // Option 1: update the laboratory opening time.
    // Execute the following block only when this condition is true.
    if(ch=='1')

       // Perform this statement as part of the current operation.
       {

        // Read the current hour, minute and second from the RTC.
        GetRTCTimeInfo((s32 *)&hour,

                   // Pass the address of the corresponding variable to the RTC function.
                   (s32 *)&min,

                   // Pass the address of the corresponding variable to the RTC function.
                   (s32 *)&sec);


         // Clear the LCD display.
         CmdLCD(CLEAR_LCD);

         // Display the given string on the LCD.
         StrLCD("Enter hour:");
		 // Move the LCD cursor to the second row, first position.
		 CmdLCD(GOTO_LINE2_POS0);


         // Read a numeric value entered by the user.
         hour=ReadNum();


          // Execute the following block only when this condition is true.
          if(hour<=23)

          // Perform this statement as part of the current operation.
          {

               // Write the updated hour, minute and second to the RTC.
               SetRTCTimeInfo(hour,min,sec);

               // Clear the LCD display.
               CmdLCD(CLEAR_LCD);

               // Display the given string on the LCD.
               StrLCD("Hour Saved");

			   // Wait for the specified number of seconds.
			   delay_s(1);

          // End the current block.
          }

		    // Execute this block when the preceding conditions are false.
		    else
		
		    // Perform this statement as part of the current operation.
		    {
		
		        // Clear the LCD display.
		        CmdLCD(CLEAR_LCD);
		
		        // Display the given string on the LCD.
		        StrLCD("Invalid Hour");

				// Wait for the specified number of seconds.
				delay_s(1);
		
		    // End the current block.
		    }

       // End the current block.
       }

        // Edit Minute 

        // Option 2: change the RTC minute.
        // Option 2: update the laboratory closing time.
    // Check this condition when the previous condition was false.
    else if(ch=='2')

        // Perform this statement as part of the current operation.
        {

            // Read the current hour, minute and second from the RTC.
            GetRTCTimeInfo((s32 *)&hour,

                           // Pass the address of the corresponding variable to the RTC function.
                           (s32 *)&min,

                           // Pass the address of the corresponding variable to the RTC function.
                           (s32 *)&sec);


            // Clear the LCD display.
            CmdLCD(CLEAR_LCD);

            // Display the given string on the LCD.
            StrLCD("Enter minute:");
			// Move the LCD cursor to the second row, first position.
			CmdLCD(GOTO_LINE2_POS0);


            // Read a numeric value entered by the user.
            min=ReadNum();


            // Execute the following block only when this condition is true.
            if(min<=59)

            // Perform this statement as part of the current operation.
            {

                // Write the updated hour, minute and second to the RTC.
                SetRTCTimeInfo(hour,min,sec);


                // Clear the LCD display.
                CmdLCD(CLEAR_LCD);

                // Display the given string on the LCD.
                StrLCD("Minute Saved");

				// Wait for the specified number of seconds.
				delay_s(1);


            // End the current block.
            }

            // Execute this block when the preceding conditions are false.
            else

            // Perform this statement as part of the current operation.
            {

                // Clear the LCD display.
                CmdLCD(CLEAR_LCD);

                // Display the given string on the LCD.
                StrLCD("Invalid Minute");

				// Wait for the specified number of seconds.
				delay_s(1);

            // End the current block.
            }

        // End the current block.
        }


        // Edit Second 

        // Option 3: change the RTC second.
        // Check this condition when the previous condition was false.
        else if(ch=='3')

        // Perform this statement as part of the current operation.
        {

            // Read the current hour, minute and second from the RTC.
            GetRTCTimeInfo((s32 *)&hour,

                           // Pass the address of the corresponding variable to the RTC function.
                           (s32 *)&min,

                           // Pass the address of the corresponding variable to the RTC function.
                           (s32 *)&sec);


            // Clear the LCD display.
            CmdLCD(CLEAR_LCD);

            // Display the given string on the LCD.
            StrLCD("Enter second:");
			// Move the LCD cursor to the second row, first position.
			CmdLCD(GOTO_LINE2_POS0);


            // Read a numeric value entered by the user.
            sec=ReadNum();


            // Execute the following block only when this condition is true.
            if(sec<=59)

            // Perform this statement as part of the current operation.
            {

                // Write the updated hour, minute and second to the RTC.
                SetRTCTimeInfo(hour,min,sec);


                // Clear the LCD display.
                CmdLCD(CLEAR_LCD);

                // Display the given string on the LCD.
                StrLCD("Second Saved");

				// Wait for the specified number of seconds.
				delay_s(1);

            // End the current block.
            }

            // Execute this block when the preceding conditions are false.
            else

            // Perform this statement as part of the current operation.
            {

                // Clear the LCD display.
                CmdLCD(CLEAR_LCD);

                // Display the given string on the LCD.
                StrLCD("Invalid Second");

				// Wait for the specified number of seconds.
				delay_s(1);

            // End the current block.
            }

        // End the current block.
        }


        //Edit Date 

        // Option 4: change the calendar date.
        // Check this condition when the previous condition was false.
        else if(ch=='4')

        // Perform this statement as part of the current operation.
        {

            // Read the current date, month and year from the RTC.
            GetRTCDateInfo((s32 *)&date,

                           // Pass the address of the corresponding variable to the RTC function.
                           (s32 *)&month,

                           // Pass the address of the corresponding variable to the RTC function.
                           (s32 *)&year);


            // Clear the LCD display.
            CmdLCD(CLEAR_LCD);

            // Display the given string on the LCD.
            StrLCD("Enter date:");
			// Move the LCD cursor to the second row, first position.
			CmdLCD(GOTO_LINE2_POS0);


            // Read a numeric value entered by the user.
            date=ReadNum();


            // Execute the following block only when this condition is true.
            if(date>=1 && date<=31)

            // Perform this statement as part of the current operation.
            {

                // Write the updated date, month and year to the RTC.
                SetRTCDateInfo(date,month,year);


                // Clear the LCD display.
                CmdLCD(CLEAR_LCD);

                // Display the given string on the LCD.
                StrLCD("Date Saved");

				// Wait for the specified number of seconds.
				delay_s(1);

            // End the current block.
            }

            // Execute this block when the preceding conditions are false.
            else

            // Perform this statement as part of the current operation.
            {

                // Clear the LCD display.
                CmdLCD(CLEAR_LCD);

                // Display the given string on the LCD.
                StrLCD("Invalid Date");

				// Wait for the specified number of seconds.
				delay_s(1);

            // End the current block.
            }

        // End the current block.
        }


        //Edit Month 

        // Option 5: change the month.
        // Check this condition when the previous condition was false.
        else if(ch=='5')

        // Perform this statement as part of the current operation.
        {

            // Read the current date, month and year from the RTC.
            GetRTCDateInfo((s32 *)&date,

                           // Pass the address of the corresponding variable to the RTC function.
                           (s32 *)&month,

                           // Pass the address of the corresponding variable to the RTC function.
                           (s32 *)&year);


            // Clear the LCD display.
            CmdLCD(CLEAR_LCD);

            // Display the given string on the LCD.
            StrLCD("Enter month:");
			// Move the LCD cursor to the second row, first position.
			CmdLCD(GOTO_LINE2_POS0);


            // Read a numeric value entered by the user.
            month=ReadNum();


            // Execute the following block only when this condition is true.
            if(month>=1 && month<=12)

            // Perform this statement as part of the current operation.
            {

                // Write the updated date, month and year to the RTC.
                SetRTCDateInfo(date,month,year);


                // Clear the LCD display.
                CmdLCD(CLEAR_LCD);

                // Display the given string on the LCD.
                StrLCD("Month Saved");

				// Wait for the specified number of seconds.
				delay_s(1);

            // End the current block.
            }

            // Execute this block when the preceding conditions are false.
            else

            // Perform this statement as part of the current operation.
            {

                // Clear the LCD display.
                CmdLCD(CLEAR_LCD);

                // Display the given string on the LCD.
                StrLCD("Invalid Month");

				// Wait for the specified number of seconds.
				delay_s(1);
            // End the current block.
            }

        // End the current block.
        }


        // Edit Year 

        // Option 6: change the year.
        // Check this condition when the previous condition was false.
        else if(ch=='6')

        // Perform this statement as part of the current operation.
        {

            // Read the current date, month and year from the RTC.
            GetRTCDateInfo((s32 *)&date,

                           // Pass the address of the corresponding variable to the RTC function.
                           (s32 *)&month,

                           // Pass the address of the corresponding variable to the RTC function.
                           (s32 *)&year);


            // Clear the LCD display.
            CmdLCD(CLEAR_LCD);

            // Display the given string on the LCD.
            StrLCD("Enter year:");
			// Move the LCD cursor to the second row, first position.
			CmdLCD(GOTO_LINE2_POS0);


            // Read a numeric value entered by the user.
            year=ReadNum();


            // Execute the following block only when this condition is true.
            if(year>=2000 && year<=2099)

            // Perform this statement as part of the current operation.
            {

                // Write the updated date, month and year to the RTC.
                SetRTCDateInfo(date,month,year);


                // Clear the LCD display.
                CmdLCD(CLEAR_LCD);

                // Display the given string on the LCD.
                StrLCD("Year Saved");

				// Wait for the specified number of seconds.
				delay_s(1);

            // End the current block.
            }

            // Execute this block when the preceding conditions are false.
            else

            // Perform this statement as part of the current operation.
            {

                // Clear the LCD display.
                CmdLCD(CLEAR_LCD);

                // Display the given string on the LCD.
                StrLCD("Invalid Year");

				// Wait for the specified number of seconds.
				delay_s(1);

            // End the current block.
            }

        // End the current block.
        }


        // Edit Day of Week 

        // Option 7: set the day of the week (0 = Sunday to 6 = Saturday).
        // Check this condition when the previous condition was false.
        else if(ch=='7')

        // Perform this statement as part of the current operation.
        {

            // Clear the LCD display.
            CmdLCD(CLEAR_LCD);

            // Display the given string on the LCD.
            StrLCD("0=SUN 6=SAT");


            // Move the LCD cursor to the second row, first position.
            CmdLCD(GOTO_LINE2_POS0);

            // Display the given string on the LCD.
            StrLCD("Enter day:");
			// Send the specified command to the LCD.
			CmdLCD(GOTO_LINE2_POS0+10);


            // Read a numeric value entered by the user.
            day=ReadNum();


            // Execute the following block only when this condition is true.
            if(day<=6)

            // Perform this statement as part of the current operation.
            {

                // Set the day of the week in the RTC.
                SetRTCDay(day);


                // Clear the LCD display.
                CmdLCD(CLEAR_LCD);

                // Display the given string on the LCD.
                StrLCD("Day Saved");

				// Wait for the specified number of seconds.
				delay_s(1);

            // End the current block.
            }

            // Execute this block when the preceding conditions are false.
            else

            // Perform this statement as part of the current operation.
            {

                // Clear the LCD display.
                CmdLCD(CLEAR_LCD);

                // Display the given string on the LCD.
                StrLCD("Invalid Day");

				// Wait for the specified number of seconds.
				delay_s(1);

            // End the current block.
            }

        // End the current block.
        }


        //Exit RTC Menu 

        // Option 8: exit the RTC editing menu.
        // Check this condition when the previous condition was false.
        else if(ch=='8')

        // Perform this statement as part of the current operation.
        {

            // Clear the LCD display.
            CmdLCD(CLEAR_LCD);

            // Display the given string on the LCD.
            StrLCD("Returning...");

			// Wait for the specified number of seconds.
			delay_s(1);

            // Return from the current function.
            return;

        // End the current block.
        }

    // End the current block.
    }

// End the current block.
}




/* Device editing */
// Allows the user to change the laboratory opening or closing hour.
// Pointer parameters update the original variables declared in another file.


// Define a function with this name and parameter list.
void Edit_Device(s32 *opentime,s32 *closetime)

// Perform this statement as part of the current operation.
{

    // Clear the LCD display.
    CmdLCD(CLEAR_LCD);

    // Move the LCD cursor to the first row, first position.
    CmdLCD(GOTO_LINE1_POS0);

    // Display the given string on the LCD.
    StrLCD("1.opentime 3.Exit");


    // Move the LCD cursor to the second row, first position.
    CmdLCD(GOTO_LINE2_POS0);

    // Display the given string on the LCD.
    StrLCD("2.closetime");


    // Read a key pressed on the keypad.
    ch=KeyScan();


    // Execute the following block only when this condition is true.
    if(ch=='1')

    // Perform this statement as part of the current operation.
    {

        // Clear the LCD display.
        CmdLCD(CLEAR_LCD);

        // Display the given string on the LCD.
        StrLCD("Enter opentime:");

		// Move the LCD cursor to the second row, first position.
		CmdLCD(GOTO_LINE2_POS0);

        *opentime=ReadNum();


        // Clear the LCD display.
        CmdLCD(CLEAR_LCD);

        // Display the given string on the LCD.
        StrLCD("opentime Saved");
		// Wait for the specified number of seconds.
		delay_s(1);

    // End the current block.
    }

    // Check this condition when the previous condition was false.
    else if(ch=='2')

    // Perform this statement as part of the current operation.
    {

        // Clear the LCD display.
        CmdLCD(CLEAR_LCD);

        // Display the given string on the LCD.
        StrLCD("Enter closetime:");

		// Move the LCD cursor to the second row, first position.
		CmdLCD(GOTO_LINE2_POS0);
        *closetime=ReadNum();


        // Clear the LCD display.
        CmdLCD(CLEAR_LCD);

        // Display the given string on the LCD.
        StrLCD("closetime Saved");
		// Wait for the specified number of seconds.
		delay_s(1);
    // End the current block.
    }

    // Execute this block when the preceding conditions are false.
    else

    // Perform this statement as part of the current operation.
    {

        // Clear the LCD display.
        CmdLCD(CLEAR_LCD);

        // Display the given string on the LCD.
        StrLCD("Return to main");
		// Wait for the specified number of seconds.
		delay_s(1);

    // End the current block.
    }

// End the current block.
}




/* Main Menu */
// Displays the main menu and calls the function for the selected option.


// Define a function with this name and parameter list.
void Main_Menu(void)

// Perform this statement as part of the current operation.
{

    // Repeat the following statements while this condition is true.
    while(1)

    // Perform this statement as part of the current operation.
    {

        // Clear the LCD display.
        CmdLCD(CLEAR_LCD);


        // Move the LCD cursor to the first row, first position.
        CmdLCD(GOTO_LINE1_POS0);

        // Display the given string on the LCD.
        StrLCD("1.RTC 2.DEVICE");


        // Move the LCD cursor to the second row, first position.
        CmdLCD(GOTO_LINE2_POS0);

        // Display the given string on the LCD.
        StrLCD("3.EXIT");


        // Read the user's main-menu selection.
        // Read the main-menu choice from the keypad.
        choice=KeyScan();


        // Wait for key release

        // Repeat the following statements while this condition is true.
        while(ColScan()==0);


        // Execute the selected menu operation.
        // Select a block according to the value of this expression.
        switch(choice)

        // Perform this statement as part of the current operation.
        {

            // Open the RTC editing menu.
            // Handle this particular menu selection.
            case '1':

                // Call the RTC editing menu function.
                Edit_RTC();

                // Return from the current function.
                return;


            // Open the laboratory device timing menu.
            // Handle this particular menu selection.
            case '2':

                // Call the device timing menu and pass pointers to the time variables.
                Edit_Device(&opentime,&closetime);

                // Return from the current function.
                return;


            // Exit the main menu.
            // Handle this particular menu selection.
            case '3':

                // Return from the current function.
                return;


            // Handle any selection not matched by the cases above.
            default:

                // Clear the LCD display.
                CmdLCD(CLEAR_LCD);

                // Display the given string on the LCD.
                StrLCD("Invalid Choice");

                // Wait for the specified number of seconds.
                delay_s(1);

                // Exit the current loop or switch statement.
                break;

        // End the current block.
        }

    // End the current block.
    }

// End the current block.
}

// Emergency mode
// Disables both controlled devices, activates the buzzer and displays
// an emergency message on the LCD for five seconds.
 
// Define a function with this name and parameter list.
void emergency_mode(void)
// Perform this statement as part of the current operation.
{
    // Configure device control pins and buzzer pin as GPIO outputs.
	// Configure the selected GPIO pins as outputs by setting their direction bits.
	IODIR0|=(1<<DEVICE1)|(1<<DEVICE2)|(1<<BUZZER);
	// Turn OFF device 1.
	// Clear the selected GPIO output bits to drive those pins LOW.
	IOCLR0=(1<<DEVICE1);
	// Turn OFF device 2.
	// Clear the selected GPIO output bits to drive those pins LOW.
	IOCLR0=(1<<DEVICE2);
	// Turn ON the buzzer to indicate an emergency.
	// Set the selected GPIO output bit(s) to drive those pins HIGH.
	IOSET0=(1<<BUZZER);
	
	// Display the emergency message on the LCD.
	// Clear the LCD display.
	CmdLCD(CLEAR_LCD);
	// Display the given string on the LCD.
	StrLCD("EMERGENCY");
	// Keep the emergency indication active for five seconds.
	// Wait for the specified number of seconds.
	delay_s(5);
	// Turn OFF the buzzer after the delay.
	// Clear the selected GPIO output bits to drive those pins LOW.
	IOCLR0=(1<<BUZZER);
	// Clear the LCD display.
	CmdLCD(CLEAR_LCD);


// End the current block.
}

interr
