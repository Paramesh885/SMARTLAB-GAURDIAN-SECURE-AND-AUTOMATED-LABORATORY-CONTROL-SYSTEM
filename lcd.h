// lcd.h

#include "type.h"       // Includes user-defined data types such as u8, s8, u32, s32 and f32.


// Function declaration to write an 8-bit byte to the LCD.
void WriteLCD(u8 byte);

// Function declaration to send a command to the LCD.
void CmdLCD(u8 cmd);

// Function declaration to initialize the LCD.
void InitLCD(void);

// Function declaration to display a single ASCII character on the LCD.
void CharLCD(u8 asciiVal);

// Function declaration to display a string on the LCD.
void StrLCD(s8 *);

// Function declaration to display an unsigned 32-bit integer on the LCD.
void U32LCD(u32);

// Function declaration to display a signed 32-bit integer on the LCD.
void S32LCD(s32);

// Function declaration to display a floating-point number with the specified decimal places.
void F32LCD(f32, u8 nDP);

// Function declaration to create custom characters in LCD CGRAM.
void BuildCGRAM(const u8 *p, u8 nBytes);
