// defines.h
// Header file containing bitwise manipulation macros for embedded systems

// Writes an 8-bit value (BYTE) into a target variable (WORD) starting at STARTBIT
#define WRITEBYTE(WORD,STARTBIT,BYTE) WORD=((WORD&~(0xFF<<STARTBIT))|(BYTE<<STARTBIT))

// Reads the state (0 or 1) of a specific BIT within WORD
#define READBIT(WORD,BIT) ((WORD>>BIT)&1)

// Sets (forces to 1) a specific BIT within WORD
#define SETBIT(WORD,BIT) WORD=(WORD|(1<<BIT))

// Clears (forces to 0) a specific BIT within WORD
#define CLRBIT(WORD,BIT) WORD=(WORD&~(1<<BIT))

// Writes a 4-bit value (nibble) into WORD starting at STARTBIT
#define WRITENIBBLE(WORD,STARTBIT,BYTE) WORD=((WORD&~(0xF<<STARTBIT))|(BYTE<<STARTBIT))

// Reads a single bit at the NIBBLE bit offset (Note: masks with 1 instead of 0xF)
#define READNIBBLE(WORD,NIBBLE) ((WORD>>NIBBLE)&1)

// Add more macros as & when required for future reusability
