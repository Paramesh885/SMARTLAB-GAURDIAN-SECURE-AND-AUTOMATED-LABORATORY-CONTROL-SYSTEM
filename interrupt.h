// Include user-defined data types
#include "type.h"

// Define DEVICE1 as GPIO pin number 6
#define DEVICE1 6

// Define DEVICE2 as GPIO pin number 7
#define DEVICE2 7

// Define BUZZER as GPIO pin number 5
#define BUZZER 5


// Function prototype for EINT0 Interrupt Service Routine
void eint0_isr(void) __irq;

// Function prototype for EINT1 Interrupt Service Routine
void eint1_isr(void) __irq;


// Function prototype to enable External Interrupt 0
void enable_eint0(void);

// Function prototype to enable External Interrupt 1
void enable_eint1(void);


// Function prototype for displaying and handling the main menu
void Main_Menu(void);

// Function prototype for editing Real-Time Clock settings
void Edit_RTC(void);

// Function prototype for editing device settings
// s32 pointers are used to modify the original device values
void Edit_Device(s32 *, s32 *);

// Function prototype for handling emergency operations
void emergency_mode(void);
