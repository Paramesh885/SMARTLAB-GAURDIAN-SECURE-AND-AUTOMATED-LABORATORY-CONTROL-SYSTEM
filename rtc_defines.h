//#include <lpc214x.h>  // Includes LPC214x microcontroller register definitions (currently commented).

#include "lcd.h"         // Includes LCD function declarations to display RTC information.

#include "lcd_defines.h" // Includes LCD commands and connection pin definitions.


// Function declaration to initialize the Real-Time Clock (RTC).
void RTC_Init(void);

// Function declaration to read hours, minutes and seconds from RTC.
// Pointers are used to return three values through function arguments.
void GetRTCTimeInfo(s32 *, s32 *, s32 *);

// Function declaration to display hours, minutes and seconds on LCD.
void DisplayRTCTime(u32, u32, u32);

// Function declaration to read date, month and year from RTC.
// Pointers are used to return three values through function arguments.
void GetRTCDateInfo(s32 *, s32 *, s32 *);

// Function declaration to display date, month and year on LCD.
void DisplayRTCDate(u32, u32, u32);


// Function declaration to set hours, minutes and seconds in RTC.
void SetRTCTimeInfo(u32, u32, u32);

// Function declaration to set date, month and year in RTC.
void SetRTCDateInfo(u32, u32, u32);


// Function declaration to read the current day of the week from RTC.
// Pointer is used to return the day value.
void GetRTCDay(s32 *);

// Function declaration to display the day of the week on LCD.
void DisplayRTCDay(u32);

// Function declaration to set the day of the week in RTC.
void SetRTCDay(u32);


// External declarations for RTC variables (currently commented).
// extern s32 hour, min, sec, date, month, year, day;


// Array to hold names of days of the week.
// This is a comment describing the purpose of the array.


// Enumeration for days of the week (currently commented).
// SUN = 0, MON = 1, TUE = 2, WED = 3,
// THU = 4, FRI = 5, SAT = 6.
