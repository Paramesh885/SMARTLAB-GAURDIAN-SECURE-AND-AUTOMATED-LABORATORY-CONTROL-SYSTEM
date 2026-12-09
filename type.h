// types.h
// Custom shorthand data type definitions for embedded C portability and readability

typedef unsigned int u32;           // Unsigned 32-bit integer (0 to 4,294,967,295)
typedef signed char s8;             // Signed 8-bit integer (-128 to 127)
typedef signed int s32;             // Signed 32-bit integer (-2,147,483,648 to 2,147,483,647)
typedef unsigned char u8;           // Unsigned 8-bit integer (0 to 255)
typedef float f32;                  // 32-bit single-precision floating-point number
typedef volatile unsigned int vu8;  // Volatile unsigned 32-bit integer (prevents compiler optimization for hardware registers)
