/*
 * lcd.h
 *
 *  Created on: 2025/02/21
 *      Author: Tom Andrivet
 */
#ifndef LCD_H_
#define LCD_H_

#include <stdint.h>
#include <stdbool.h>

// LCD dimensions and limits
#define LCD_WIDTH 240
#define LCD_HEIGHT 320
#define LCD_X_MAX 0x00EF
#define LCD_Y_MAX 0x013F

// Initialize the LCD
void lcd_init(void);

// Reset X-axis cursor
void lcd_reset_cursor_x();
// Reset Y-axis cursor
void lcd_reset_cursor_y();

// Reset cursors
void lcd_reset_cursors();

// Set X-axis cursor range
void lcd_set_cursor_x(uint16_t pixelMin, uint16_t pixelMax);

// Set Y-axis cursor range
void lcd_set_cursor_y(uint16_t pixelMin, uint16_t pixelMax);

// Set cursor positions
void lcd_set_cursors(uint8_t cmd, uint16_t pixelMin, uint16_t pixelMax);

// Convert RGB888 format to RGB565 format
uint16_t rgb888torgb565(uint8_t red, uint8_t green, uint8_t blue);

// Draw filled rectangles or areas with specified color
void lcd_draw_color(uint8_t r, uint8_t g, uint8_t b, uint16_t x_start, uint16_t x_stop, uint16_t y_start, uint16_t y_stop);
void lcd_draw_color_16(uint16_t color, uint16_t x_start, uint16_t x_stop, uint16_t y_start, uint16_t y_stop);
void lcd_draw_color_callback(uint16_t x_start, uint16_t x_stop, uint16_t y_start, uint16_t y_stop, uint16_t (*callColor)(uint16_t, uint16_t));

// Draw rectangle outlines
void lcd_draw_rectangle(uint8_t r, uint8_t g, uint8_t b, uint16_t x_start, uint16_t x_stop, uint16_t y_start, uint16_t y_stop);
void lcd_draw_rectangle_callback(uint16_t x_start, uint16_t x_stop, uint16_t y_start, uint16_t y_stop, uint16_t (*callColor)(uint16_t, uint16_t));

// Draw the entire background with a solid color or callback function
void lcd_draw_background(uint8_t r, uint8_t g, uint8_t b);
void lcd_draw_background_callback(uint16_t (*callColor)(uint16_t, uint16_t));

// Draw a single character on the screen
void lcd_draw_letter(char c, uint8_t type, uint16_t off, uint16_t x, uint16_t y, uint8_t r, uint8_t g, uint8_t b);
void lcd_draw_letter_callback(char c, uint8_t type, uint16_t off, uint16_t x, uint16_t y, uint16_t (*colorLetter)(uint16_t, uint16_t));

// Draw strings on the screen
void lcd_draw_str(char *c, uint8_t type, uint16_t x, uint16_t y, uint8_t r, uint8_t g, uint8_t b);
void lcd_draw_str_callback(char *c, uint8_t type, uint16_t x, uint16_t y, uint16_t (*colorLetter)(uint16_t, uint16_t));

// Draw a line with color callbacks for foreground and background
void lcd_draw_line_callback(uint16_t x0, uint16_t x1, uint16_t y0, uint16_t y1, uint16_t (*colorLine)(uint16_t, uint16_t), uint16_t (*colorBackground)(uint16_t, uint16_t));

/**
 * Define the Vertical Scrolling Zone
 *
 * @param tfa  Top Fixed Area
 * @param bfa  Bottom Fixed Area
 */
void lcd_set_vertical_scrolling(uint16_t tfa, uint16_t bfa);

/**
 * Make the Vertical Scroll from the start address
 *
 * @param vsp  Vertical Scroll Start Address
 */
void lcd_make_vertical_scrolling(uint16_t vsp);

// Initialize the LCD driver
void ILI9341_Initial(void);

#endif /* LCD_H */
