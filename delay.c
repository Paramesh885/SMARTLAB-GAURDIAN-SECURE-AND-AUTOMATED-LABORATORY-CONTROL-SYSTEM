// delay.c
// Software-based blocking delay functions calibrated for a 12 MHz instruction cycle

#include "type.h" // Custom data type definitions (e.g., u32 for unsigned 32-bit int)

// Generates an approximate delay in microseconds (us)
void delay_us(u32 dlyUs)
{
    // Multiply by 12 assuming 12 loop iterations take ~1 microsecond
    for(dlyUs*=12; dlyUs>0; dlyUs--);
}

// Generates an approximate delay in milliseconds (ms)
void delay_ms(u32 dlyMs)
{
    // Multiply by 12,000 assuming 12,000 loop iterations take ~1 millisecond
    for(dlyMs*=12000; dlyMs>0; dlyMs--);
}

// Generates an approximate delay in seconds (s)
void delay_s(u32 dlyS)
{
    // Multiply by 12,000,000 assuming 12,000,000 loop iterations take ~1 second
    for(dlyS*=12000000; dlyS>0; dlyS--);
}[cite: 2]
