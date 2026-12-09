// Include LPC2148 register definitions
#include <LPC21xx.h>

// Include user-defined data types
#include "type.h"

// Include delay functions
#include "delay.h"

// Include interrupt function declarations
#include "interrupt.h"


// Define P0.1 as EINT0 pin number
#define EINT0_PIN_0_1    1

// Define VIC channel number for EINT0
#define EINT0_VIC_CHNO   14

// Define LED pin number for EINT0 status
#define EINT0_STATUS_LED 16

// Define PINSEL value to configure P0.1 as EINT0
#define EINT0_PIN_FUNC 0x0000000c


// Define P0.3 as EINT1 pin number
#define EINT1_PIN_0_3    3

// Define VIC channel number for EINT1
#define EINT1_VIC_CHNO   15

// Define LED pin number for EINT1 status
#define EINT1_STATUS_LED 17

// Define PINSEL value for EINT1 configuration
#define EINT1_PIN_FUNC   0x000000CC


// Global variable to indicate menu selection
u32 menu_flag;

// Global volatile variable to indicate emergency condition
vu8 emer_flag = 0;


// Global variable used for counting
u32 count;


// Function to enable External Interrupt 0
void enable_eint0(void)
{
    // Clear the function selection bits of P0.1
    PINSEL0 &= ~(3 << (1 * 2));

    // Configure P0.1 as EINT0
    PINSEL0 |= EINT0_PIN_FUNC;

    // Configure VIC vector slot 0 with interrupt channel 14
    // Bit 5 enables the vector slot
    VICVectCntl0 = (1 << 5) | EINT0_VIC_CHNO;

    // Load the address of EINT0 ISR into VIC vector slot 0
    VICVectAddr0 = (unsigned)eint0_isr;

    // Enable EINT0 interrupt in VIC
    VICIntEnable = 1 << EINT0_VIC_CHNO;

    // Configure EINT0 as edge-triggered interrupt
    EXTMODE = (1 << 0);

    // Configure EINT0 for falling-edge triggering
    EXTPOLAR &= ~(1 << 0);
}


// Function to enable External Interrupt 1
void enable_eint1(void)
{
    // Clear the function selection bits of P0.3
    PINSEL0 &= ~(3 << (3 * 2));

    // Configure P0.3 as EINT1
    PINSEL0 |= EINT1_PIN_FUNC;

    // Configure VIC vector slot 1 with interrupt channel 15
    VICVectCntl1 = (1 << 5) | EINT1_VIC_CHNO;

    // Load the address of EINT1 ISR into VIC vector slot 1
    VICVectAddr1 = (unsigned)eint1_isr;

    // Enable EINT1 interrupt in VIC
    VICIntEnable = 1 << EINT1_VIC_CHNO;

    // Configure EINT1 as edge-triggered interrupt
    EXTMODE = (1 << 1);

    // Configure EINT1 for falling-edge triggering
    EXTPOLAR &= ~(1 << 1);
}


// Interrupt Service Routine for EINT0
void eint0_isr(void) __irq
{
    // Delay statement (currently commented)
    // delay_ms(1000);

    // Set menu flag to indicate menu operation
    menu_flag = 1;

    // Clear EINT0 interrupt flag
    EXTINT = 1 << 0;

    // Inform VIC that interrupt servicing is completed
    VICVectAddr = 0;
}


// Interrupt Service Routine for EINT1
void eint1_isr(void) __irq
{
    // Generate a delay of 1000 milliseconds
    delay_ms(1000);

    // Set emergency flag to indicate emergency condition
    emer_flag = 1;

    // Clear EINT1 interrupt flag
    EXTINT = 1 << 1;

    // Inform VIC that interrupt servicing is completed
    VICVectAddr = 0;
}
