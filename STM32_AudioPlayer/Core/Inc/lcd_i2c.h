// lcd_i2c.h

#ifndef INC_LCD_I2C_H_
#define INC_LCD_I2C_H_

#include "main.h"

// IMPORTANT: You may need to change this address.
// Common addresses are 0x27 or 0x3F.
#define SLAVE_ADDRESS_LCD 0x27 << 1 // Use 0x27 or 0x3F

void lcd_init(void);
void lcd_send_cmd(char cmd);
void lcd_send_data(char data);
void lcd_send_string(char *str);
void lcd_put_cur(int row, int col);
void lcd_clear(void);

#endif /* INC_LCD_I2C_H_ */
