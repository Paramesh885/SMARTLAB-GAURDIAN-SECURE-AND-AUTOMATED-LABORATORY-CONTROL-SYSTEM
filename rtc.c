#include "type.h"          // Includes user-defined data types such as u8, s32 and u32.

#include "lcd_defines.h"   // Includes LCD commands and LCD pin definitions.

#include <lpc214x.h>       // Includes LPC2148 microcontroller register definitions.

#include "lcd.h"           // Includes LCD function declarations.

#include "rtc_defines.h"   // Includes RTC register definitions.

#define LPC2129 0          // Defines LPC2129 processor selection as 0.

#define LPC2148 1          // Defines LPC2148 processor selection as 1.

#define CPU LPC2148        // Selects LPC2148 as the target microcontroller.

#define FOSC 12000000      // Defines the external crystal oscillator frequency as 12 MHz.

#define CCLK (FOSC*5)      // Calculates CPU clock frequency: 12 MHz x 5 = 60 MHz.

#define PCLK (CCLK/4)      // Calculates peripheral clock frequency: 60 MHz / 4 = 15 MHz.


// RTC PRESCALER CALCULATION MACROS

// RTC requires a 32.768 kHz clock for one-second counter increments.

// PREINT and PREFRAC are used to divide PCLK to generate the required RTC clock.

// PREINT = Integer part of (PCLK / 32768) - 1.

// PREFRAC = PCLK - ((PREINT + 1) * 32768).

// These calculations are applicable when using the PCLK-based RTC clock source.

// Note: Calculation information is taken from the LPC2129 user manual.

#define PREINT_VAL  ((int) ((PCLK / 32768) - 1))  // Calculates the integer prescaler value.

#define PREFRAC_VAL (PCLK -((PREINT_VAL + 1) * 32768)) // Calculates the fractional prescaler value.


// RTC CONTROL REGISTER (CCR) BIT DEFINITIONS.

// Bit 0: Clock Enable. 1 = RTC enabled, 0 = RTC disabled.

#define RTC_ENABLE (1<<0)  // Sets bit 0 of the RTC control register.


// Bit 1: Clock Reset. 1 = Resets RTC counters, 0 = Normal operation.

#define RTC_RESET (1<<1)   // Sets bit 1 of the RTC control register.


// ONLY FOR LPC2148.

// Bit 4: Clock Source Select.

// 1 = External 32.768 kHz oscillator.
// 0 = PCLK-based clock source.

#define RTC_CLKSRC (1<<4)  // Sets bit 4 to select the external RTC clock source.


// Array containing three-letter names of the days of the week.

char week[][4] = {"SUN","MON","TUE","WED","THU","FRI","SAT"};


// FUNCTION: Initialize the Real-Time Clock.

void RTC_Init(void)
{
    // Disable RTC counters and reset the RTC.
    CCR = RTC_RESET;

    // Check whether the selected processor is LPC2129.
    #if (CPU == LPC2129)

    // Configure the integer part of the RTC prescaler.
    PREINT = PREINT_VAL;

    // Configure the fractional part of the RTC prescaler.
    PREFRAC = PREFRAC_VAL;

    // Enable the RTC counters.
    CCR = RTC_ENABLE;

    // Check whether the selected processor is LPC2148.
    #elif (CPU == LPC2148)

    // Enable RTC and select the external 32.768 kHz clock source.
    CCR = RTC_ENABLE | RTC_CLKSRC;

    #endif
}


// FUNCTION: Read the current RTC time.

void GetRTCTimeInfo(s32 *hour, s32 *minute, s32 *second)
{
    // Read the hour register and store its value at the given address.
    *hour = HOUR;

    // Read the minute register and store its value at the given address.
    *minute = MIN;

    // Read the second register and store its value at the given address.
    *second = SEC;
}


// FUNCTION: Display RTC time on the LCD in HH:MM:SS format.

void DisplayRTCTime(u32 hour, u32 minute, u32 second)
{
    // Move the LCD cursor to the first row, first column.
    CmdLCD(GOTO_LINE1_POS0);

    // Extract the tens digit of the hour and convert it into ASCII.
    CharLCD((hour/10)+48);

    // Extract the units digit of the hour and convert it into ASCII.
    CharLCD((hour%10)+48);

    // Display colon separator.
    CharLCD(':');

    // Extract the tens digit of the minute and convert it into ASCII.
    CharLCD((minute/10)+0x30);

    // Extract the units digit of the minute and convert it into ASCII.
    CharLCD((minute%10)+0x30);

    // Display colon separator.
    CharLCD(':');

    // Extract the tens digit of the second and convert it into ASCII.
    CharLCD((second/10)+'0');

    // Extract the units digit of the second and convert it into ASCII.
    CharLCD((second%10)+'0');
}


// FUNCTION: Read the current RTC date.

void GetRTCDateInfo(s32 *date, s32 *month, s32 *year)
{
    // Read the date-of-month register.
    *date = DOM;

    // Read the month register.
    *month = MONTH;

    // Read the year register.
    *year = YEAR;
}


// FUNCTION: Display RTC date on LCD in DD/MM/YYYY format.

void DisplayRTCDate(u32 date, u32 month, u32 year)
{
    // Move the LCD cursor to the second row, first column.
    CmdLCD(GOTO_LINE2_POS0);

    // Display the tens digit of the date.
    CharLCD((date/10)+48);

    // Display the units digit of the date.
    CharLCD((date%10)+48);

    // Display slash separator.
    CharLCD('/');

    // Display the tens digit of the month.
    CharLCD((month/10)+0x30);

    // Display the units digit of the month.
    CharLCD((month%10)+0x30);

    // Display slash separator.
    CharLCD('/');

    // Display the complete year using the unsigned integer LCD function.
    U32LCD(year);
}


// FUNCTION: Set the RTC time.

void SetRTCTimeInfo(u32 hour, u32 minute, u32 second)
{
    // Set the hour register.
    HOUR = hour;

    // Set the minute register.
    MIN = minute;

    // Set the second register.
    SEC = second;
}


// FUNCTION: Set the RTC date.

void SetRTCDateInfo(u32 date, u32 month, u32 year)
{
    // Set the date-of-month register.
    DOM = date;

    // Set the month register.
    MONTH = month;

    // Set the year register.
    YEAR = year;
}


// FUNCTION: Read the current day of the week.

void GetRTCDay(s32 *day)
{
    // Read the day-of-week register and store its value.
    *day = DOW;
}


// FUNCTION: Display the current day of the week on LCD.

void DisplayRTCDay(u32 day)
{
    // Move the LCD cursor to the first row, twelfth column (position 11).
    CmdLCD(GOTO_LINE1_POS0+11);

    // Display the corresponding three-letter day name from the week array.
    StrLCD(week[day]);
}


// FUNCTION: Set the day of the week in RTC.

void SetRTCDay(u32 day)
{
    // Write the given day value into the RTC day-of-week register.
    DOW = day;
}
