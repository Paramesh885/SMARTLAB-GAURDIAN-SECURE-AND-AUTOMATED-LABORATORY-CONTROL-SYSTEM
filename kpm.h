// Include user-defined data types
#include "type.h"


// Function prototype to initialize the 4x4 matrix keypad
void InitKPM(void);

// Function prototype to scan the keypad columns
// Returns an 8-bit unsigned integer
u8 ColScan(void);

// Function prototype to check which row is selected
// Returns an 8-bit unsigned integer
u8 RowCheck(void);

// Function prototype to check which column is selected
// Returns an 8-bit unsigned integer
u8 ColCheck(void);

// Function prototype to scan the keypad and identify the pressed key
// Returns the key value as an 8-bit unsigned integer
u8 KeyScan(void);

// Function prototype to read a multi-digit number from the keypad
// Returns the entered number as a 32-bit unsigned integer
u32 ReadNum(void);

// Function prototype to read two values from the keypad
// Uses pointers to store the values in the original variables
void ReadNum2(u8 *, u8 *);
