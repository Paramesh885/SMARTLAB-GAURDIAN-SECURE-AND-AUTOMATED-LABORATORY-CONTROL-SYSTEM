// lcd_defines.h

// HD44780 LCD Controller Commands

#define CLEAR_LCD            0x01  // Clears the entire LCD display and moves cursor to the first position.

#define RET_CUR_HOME         0x02  // Returns the cursor to the home position (first row, first column).

#define SHIFT_CUR_RIGHT      0x06  // Moves the cursor one position to the right after writing data.

#define SHIFT_CUR_LEFT       0x07  // Moves the cursor one position to the left after writing data.

#define DSP_OFF              0x08  // Turns OFF the LCD display.

#define DSP_ON_CUR_OFF       0x0c  // Turns ON the display and turns OFF the cursor.

#define DSP_ON_CUR_ON        0x0E  // Turns ON the display and cursor without blinking.

#define DSP_ON_CUR_BLINK     0x0F  // Turns ON the display and cursor blinking.

#define SHIFT_DISP_LEFT      0x10  // Shifts the entire LCD display one position to the left.

#define SHIFT_DISP_RIGHT     0x14  // Shifts the entire LCD display one position to the right.

#define MODE_8BIT_1LINE      0x30  // Configures LCD in 8-bit mode with one display line.

#define MODE_4BIT_1LINE      0x20  // Configures LCD in 4-bit mode with one display line.

#define MODE_8BIT_2LINE      0x38  // Configures LCD in 8-bit mode with two display lines.

#define MODE_4BIT_2LINE      0x28  // Configures LCD in 4-bit mode with two display lines.

#define GOTO_LINE1_POS0      0x80  // Sets the cursor to the first row, first column.

#define GOTO_LINE2_POS0      0xC0  // Sets the cursor to the second row, first column.

#define GOTO_LINE3_POS0      0x94  // Sets the cursor to the third row, first column (20x4 LCD).

#define GOTO_LINE4_POS0      0xD4  // Sets the cursor to the fourth row, first column (20x4 LCD).

#define GOTO_CGRAM_START     0x40  // Sets the address to the beginning of CGRAM for creating custom characters.


// LCD CONNECTION PINS

#define LCD_DATA 8   // Defines the starting pin P0.8 for 8-bit LCD data lines (P0.8 to P0.15).

#define LCD_RS   19  // Defines P0.19 as the Register Select (RS) pin.

#define LCD_RW   17  // Defines P0.17 as the Read/Write (RW) pin.

#define LCD_EN   18  // Defines P0.18 as the Enable (EN) pin.
