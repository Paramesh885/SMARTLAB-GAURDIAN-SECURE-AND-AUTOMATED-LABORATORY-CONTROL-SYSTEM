// tsop.h
// Header file defining hardware pin mappings, RC5 protocol timing constants, and function prototypes

#include <lpc214x.h>                    // LPC214x microcontroller register definitions

/*================ RC5 SETTINGS ================*/

#define TSOP_PIN 20                     // TSOP output is connected to P0.20 (moved away from the LCD RS pin P0.16)

/* Read the TSOP output on P0.20: shift bit 20 down to bit 0, mask it, result is 0 or 1 */
#define RC5_PIN  ((IO0PIN >> TSOP_PIN) & 1)

#define RC5_T   1778                    // Full RC5 bit time = 1778 us
#define RC5_H   889                     // Half bit time = 889 us (T/2)
#define RC5_Q   444                     // Quarter bit time = 444 us (T/4)
#define STEP_US 20                      // Polling step in us while waiting for an edge

/* Internal helper function prototypes */
static unsigned char WaitEdge(unsigned int lvl, unsigned int max_us); // Waits for a logic transition on RC5_PIN
static void WaitIdle(void);                                           // Waits for the IR line to remain idle (HIGH)

/* Public API to decode an incoming RC5 IR frame */
unsigned char RC5_Receive(unsigned int *address,   // Output: 5-bit address
                          unsigned int *command,   // Output: 6-bit command
                          unsigned int *toggle);    // Output: toggle bit
