// lcd_i2c.c

#include "lcd_i2c.h"

// This handle is defined in main.c
extern I2C_HandleTypeDef hi2c1;

// Define the bit masks for the PCF8574 I/O expander
#define RS_BIT 0x01 // Register Select bit
#define RW_BIT 0x02 // Read/Write bit (not used, set to 0)
#define EN_BIT 0x04 // Enable bit
#define BL_BIT 0x08 // Backlight bit

// Private function prototype for sending data in 4-bit mode
static void lcd_write_nibble(uint8_t nibble, uint8_t rs_bit);

// Sends a full byte (command or data) to the LCD
void lcd_send(uint8_t data, uint8_t rs_bit) {
    uint8_t upper_nibble = data & 0xF0;
    uint8_t lower_nibble = (data << 4) & 0xF0;

    lcd_write_nibble(upper_nibble, rs_bit);
    lcd_write_nibble(lower_nibble, rs_bit);
}

// Private function to write a 4-bit nibble and pulse the Enable pin
static void lcd_write_nibble(uint8_t nibble, uint8_t rs_bit) {
    uint8_t data_t[2];
    // The byte sent to the I2C backpack includes the data nibble,
    // the register select bit, and the backlight bit.
    uint8_t i2c_byte = nibble | rs_bit | BL_BIT;

    // Pulse the Enable pin (EN) high, then low, to latch the data
    data_t[0] = i2c_byte | EN_BIT; // E = 1
    data_t[1] = i2c_byte;          // E = 0

    HAL_I2C_Master_Transmit(&hi2c1, SLAVE_ADDRESS_LCD, data_t, 2, 100);
}

// Send a command to the LCD
void lcd_send_cmd(char cmd) {
    lcd_send(cmd, 0); // For commands, RS bit is 0
}

// Send data (a character) to the LCD
void lcd_send_data(char data) {
    lcd_send(data, RS_BIT); // For data, RS bit is 1
}

// Send a string to the LCD
void lcd_send_string(char *str) {
    while (*str) {
        lcd_send_data(*str++);
    }
}

// Initialize the LCD
void lcd_init(void) {
    HAL_Delay(50);
    // Sequence to put the LCD into 4-bit mode
    lcd_write_nibble(0x30, 0);
    HAL_Delay(5);
    lcd_write_nibble(0x30, 0);
    HAL_Delay(1);
    lcd_write_nibble(0x30, 0);
    HAL_Delay(1);
    lcd_write_nibble(0x20, 0); // Now in 4-bit mode

    // Configure display settings
    lcd_send_cmd(0x28); // Function Set: 4-bit, 2-line, 5x8 font
    lcd_send_cmd(0x0C); // Display ON, Cursor OFF, Blink OFF
    lcd_send_cmd(0x06); // Entry Mode: Increment cursor, no display shift
    lcd_send_cmd(0x01); // Clear display and home cursor
    HAL_Delay(2);       // The 'clear' command takes longer to execute
}

// Set cursor to a specific row and column
void lcd_put_cur(int row, int col) {
    uint8_t address;
    switch (row) {
        case 0:
            address = 0x80 + col;
            break;
        case 1:
            address = 0xC0 + col;
            break;
        default:
            address = 0x80 + col;
            break;
    }
    lcd_send_cmd(address);
}

// Clear the display screen
void lcd_clear(void) {
    lcd_send_cmd(0x01); // Use the built-in clear command
    HAL_Delay(2);       // This command needs a short delay
}
