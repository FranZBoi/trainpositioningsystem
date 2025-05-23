/*
 * SPI.c
 *
 *  Created on: 19 avr. 2024
 *      Author: Tom
 */
#include <lcd.h>
#include <stdint.h>
#include <stdbool.h>
#include <math.h>
#include <ssp.h>
#include <string.h>
#include "LPC17xx.h"
#include "fonts.h"
#include "time.h"

void lcd_init(void) {
	LPC_GPIO0->FIODIR |= 0x1 << 16; // Enable output for nCS_LCD in pin 0.16

	LPC_GPIO1->FIODIR |= 0x1 << 30; // Enable output for LCD_DC in pin 1.30
	LPC_GPIO1->FIODIR |= 0x1 << 18; // Enable output for BL_ctrl (backlight) in pin 1.18

	LPC_GPIO0->FIOPIN &= ~(0x1 << 16);
	LPC_GPIO1->FIOPIN |= 0x1 << 18; // Turn on BL_ctrl (backlight)
	ssp0_init(8, 4);
	ILI9341_Initial();
}

void lcd_cmd_enable(void) {
	LPC_GPIO1->FIOPIN &= ~(0x1 << 30); // Turn on LCD_DC
}


void lcd_cmd_disable(void) {
	LPC_GPIO1->FIOPIN |= 0x1 << 30; // Turn off LCD_DC
}

void Write_Cmd(uint8_t data) {

	while (ssp0_status_bsy()) { ; }

	lcd_cmd_enable();

	uint8_t val[1];
	val[0] = data;
	ssp0_send_buf(val, 1);
}

void Write_Cmd_Data(uint8_t data) {
	while (ssp0_status_bsy()) { ; }

	lcd_cmd_disable();

	uint8_t val[1];
	val[0] = data;
	ssp0_send_buf(val, 1);
}

void lcd_reset_cursor_x() {
	lcd_set_cursors(0x2A, 0, LCD_X_MAX);
}

void lcd_reset_cursor_y() {
	lcd_set_cursors(0x2B, 0, LCD_Y_MAX);
}

void lcd_reset_cursors() {
	lcd_reset_cursor_x();
	lcd_reset_cursor_y();
}

void lcd_set_cursor_x(uint16_t pixelMin, uint16_t pixelMax) {
	lcd_set_cursors(0x2A, pixelMin, pixelMax - 1);
}

void lcd_set_cursor_y(uint16_t pixelMin, uint16_t pixelMax) {
	lcd_set_cursors(0x2B, pixelMin, pixelMax - 1);
}

void lcd_set_cursors(uint8_t cmd, uint16_t pixelMin, uint16_t pixelMax) {
	Write_Cmd(cmd);
	Write_Cmd_Data(pixelMin >> 8);
	Write_Cmd_Data((pixelMin & 0xff));
	Write_Cmd_Data(pixelMax >> 8);
	Write_Cmd_Data((pixelMax & 0xff));
}

// Based from https://afterthoughtsoftware.com/posts/convert-rgb888-to-rgb565
uint16_t rgb888torgb565(uint8_t red, uint8_t green, uint8_t blue)
{
    uint16_t b = (blue >> 3) & 0x1f;
    uint16_t g = ((green >> 2) & 0x3f) << 5;
    uint16_t r = ((red >> 3) & 0x1f) << 11;

    return (uint16_t) (r | g | b);
}

uint16_t currentUniformColor = 0;

uint16_t uniformColor(uint16_t x, uint16_t y) {
	return currentUniformColor;
}

void lcd_draw_color(uint8_t r, uint8_t g, uint8_t b, uint16_t x_start, uint16_t x_stop, uint16_t y_start, uint16_t y_stop) {
	uint16_t color = rgb888torgb565(r, g, b);
	lcd_draw_color_16(color, x_start, x_stop, y_start, y_stop);
}

void lcd_draw_color_16(uint16_t color, uint16_t x_start, uint16_t x_stop, uint16_t y_start, uint16_t y_stop) {
	currentUniformColor = color;
	lcd_draw_color_callback(x_start, x_stop, y_start, y_stop, &uniformColor);
}

void lcd_draw_color_callback(uint16_t x_start, uint16_t x_stop, uint16_t y_start, uint16_t y_stop, uint16_t (*callColor)(uint16_t, uint16_t)) {
	Write_Cmd(0x2C);

	for (int y = y_start; y < y_stop; y++) {
		for (int x = x_start; x < x_stop; x++) {
			uint16_t color = callColor(x, y);
			Write_Cmd_Data(color >> 8);
			Write_Cmd_Data((color & 0xff));
		}
	}
}

void lcd_draw_rectangle_callback(uint16_t x_start, uint16_t x_stop, uint16_t y_start, uint16_t y_stop, uint16_t (*callColor)(uint16_t, uint16_t)) {
	lcd_set_cursor_x(x_start, x_stop);
	lcd_set_cursor_y(y_start, y_stop);

	lcd_draw_color_callback(x_start, x_stop, y_start, y_stop, callColor);

	lcd_reset_cursors();
}

void lcd_draw_rectangle(uint8_t r, uint8_t g, uint8_t b, uint16_t x_start, uint16_t x_stop, uint16_t y_start, uint16_t y_stop) {
	currentUniformColor = rgb888torgb565(r, g, b);
	lcd_draw_rectangle_callback(x_start, x_stop, y_start, y_stop, &uniformColor);
}

void lcd_draw_background(uint8_t r, uint8_t g, uint8_t b) {
	currentUniformColor = rgb888torgb565(r, g, b);
	lcd_draw_background_callback(&uniformColor);
}

void lcd_draw_background_callback(uint16_t (*callColor)(uint16_t, uint16_t)) {
	lcd_draw_color_callback(0, LCD_WIDTH, 0, LCD_HEIGHT, callColor);
}

uint8_t letterOffset = 0;
uint8_t xOffset = 0;
uint8_t yOffset = 0;
uint16_t (*colorLetterFunction)(uint16_t, uint16_t);

uint16_t getColor(int val, uint16_t x, uint16_t y) {
	if (val >> (8 - (x - xOffset)) & 1)
		return colorLetterFunction(x, y);
	return 0;
}

uint16_t letterColorSmall(uint16_t x, uint16_t y) {
	int val = SmallFont[letterOffset * 12 + y - yOffset + 4];
	return getColor(val, x, y);
}

uint16_t letterColorBig(uint16_t x, uint16_t y) {
	int val = BigFont[letterOffset * 32 + y - yOffset + 4];
	return getColor(val, x, y);
}

uint16_t letterColorSeven(uint16_t x, uint16_t y) {
	int val = SevenSegNumFont[letterOffset * 82 + y - yOffset + 4];
	return getColor(val, x, y);
}

void lcd_draw_letter(char c, uint8_t type, uint16_t off, uint16_t x, uint16_t y, uint8_t r, uint8_t g, uint8_t b) {
	currentUniformColor = rgb888torgb565(r, g, b);
	lcd_draw_letter_callback(c, type, off, x, y, &uniformColor);
}

void lcd_draw_letter_callback(char c, uint8_t type, uint16_t off, uint16_t x, uint16_t y, uint16_t (*colorLetter)(uint16_t, uint16_t)) {
	yOffset = y;
	colorLetterFunction = colorLetter;
	int larg = 0;
	int haut = 0;
	int offset = 0;
	int decal = 0;
	switch (type) {
		case 1:
			larg = SmallFont[0];
			haut = SmallFont[1];
			offset = SmallFont[2];
			decal = off * larg;
			letterOffset = c - offset;
			xOffset = x + decal;
			lcd_set_cursor_x(x + decal, x + larg + decal);
			lcd_set_cursor_y(y, y + haut);
			lcd_draw_color_callback(x + decal, x + larg + decal, y, y + haut, &letterColorSmall);
			break;
		case 2:
			larg = BigFont[0];
			haut = BigFont[1];
			offset = BigFont[2];
			decal = off * larg;
			letterOffset = c - offset;
			xOffset = x + decal;
			lcd_set_cursor_x(x + decal, x + larg + decal);
			lcd_set_cursor_y(y, y + haut);
			lcd_draw_color_callback(x + decal, x + larg + decal, y, y + haut, &letterColorBig);
			break;
		case 3:
			larg = SevenSegNumFont[0];
			haut = SevenSegNumFont[1];
			offset = SevenSegNumFont[2];
			decal = off * larg;
			letterOffset = c - offset;
			xOffset = x + decal;
			lcd_set_cursor_x(x + decal, x + larg + decal);
			lcd_set_cursor_y(y, y + haut);
			lcd_draw_color_callback(x + decal, x + larg + decal, y, y + haut, &letterColorSeven);
			break;
	}

	lcd_reset_cursors();
}

void lcd_draw_str(char *c, uint8_t type, uint16_t x, uint16_t y, uint8_t r, uint8_t g, uint8_t b) {
	currentUniformColor = rgb888torgb565(r, g, b);
	lcd_draw_str_callback(c, type, x, y, &uniformColor);
}

void lcd_draw_str_callback(char *c, uint8_t type, uint16_t x, uint16_t y, uint16_t (*colorLetter)(uint16_t, uint16_t)) {
	for (int i = 0; i < strlen(c); i++) {
		lcd_draw_letter_callback(c[i], type, i, x, y, colorLetter);
	}
}

void lcd_draw_line_callback(uint16_t x0, uint16_t x1, uint16_t y0, uint16_t y1, uint16_t (*colorLine)(uint16_t, uint16_t), uint16_t (*colorBackground)(uint16_t, uint16_t)) {
	float dx = (float)x1 - (float)x0;
	float dy = (float)y1 - (float)y0;

	float fdx = fabsf(dx);
	float fdy = fabsf(dy);

	float steps = fdx > fdy ? fdx : fdy;

	float xP = dx / steps;
	float yP = dy / steps;

	float nextX = x0;
	float nextY = y0;

	lcd_set_cursor_x(x0, x1);
	lcd_set_cursor_y(y0, y1);
	Write_Cmd(0x2C);
	for (int y = y0; y < y1; y++) {
		for (int x = x0; x < x1; x++) {
			uint16_t color = colorBackground(x, y);
			if (x == (int)floorf(nextX) && y == (int)floorf(nextY)) {
				nextX += xP;
				nextY += yP;
				color = colorLine(x, y);
			}
			Write_Cmd_Data(color >> 8);
			Write_Cmd_Data((color & 0xff));
		}
	}
}

void lcd_set_vertical_scrolling(uint16_t tfa, uint16_t bfa) {
	uint16_t vsa = LCD_HEIGHT - tfa - bfa;

    Write_Cmd(0x33);
    Write_Cmd_Data(tfa >> 8);
    Write_Cmd_Data(tfa & 0xff);
    Write_Cmd_Data(vsa >> 8);
    Write_Cmd_Data(vsa & 0xff);
    Write_Cmd_Data(bfa >> 8);
    Write_Cmd_Data(bfa & 0xff);
}

void lcd_make_vertical_scrolling(uint16_t vsp) {
    Write_Cmd(0x37);
    Write_Cmd_Data(vsp >> 8);
    Write_Cmd_Data(vsp & 0xff);
}

void ILI9341_Initial(void)
{
	Write_Cmd(0x01); //software reset
	delay_ms(50);

	Write_Cmd(0x11);
	delay_ms(120);

 	Write_Cmd(0xCF);
	Write_Cmd_Data(0x00);
	Write_Cmd_Data(0x83);
	Write_Cmd_Data(0X30);

 	Write_Cmd(0xED);
	Write_Cmd_Data(0x64);
	Write_Cmd_Data(0x03);
	Write_Cmd_Data(0X12);
	Write_Cmd_Data(0X81);

 	Write_Cmd(0xE8);
	Write_Cmd_Data(0x85);
	Write_Cmd_Data(0x01);
	Write_Cmd_Data(0x79);

 	Write_Cmd(0xCB);
	Write_Cmd_Data(0x39);
	Write_Cmd_Data(0x2C);
	Write_Cmd_Data(0x00);
	Write_Cmd_Data(0x34);
	Write_Cmd_Data(0x02);

 	Write_Cmd(0xF7);
	Write_Cmd_Data(0x20);

 	Write_Cmd(0xEA);
	Write_Cmd_Data(0x00);
	Write_Cmd_Data(0x00);


 	Write_Cmd(0xC1);    //Power control
	Write_Cmd_Data(0x11);   //SAP[2:0];BT[3:0]

 	Write_Cmd(0xC5);    //VCM control 1
	Write_Cmd_Data(0x34);
	Write_Cmd_Data(0x3D);

 	Write_Cmd(0xC7);    //VCM control 2
	Write_Cmd_Data(0xC0);

 	Write_Cmd(0x36);    // Memory Access Control
	Write_Cmd_Data(0x08);

 	Write_Cmd(0x3A);   	 // Pixel format
	Write_Cmd_Data(0x55);  //16bit

 	Write_Cmd(0xB1);   	   // Frame rate
	Write_Cmd_Data(0x00);
	Write_Cmd_Data(0x1D);  //65Hz

 	Write_Cmd(0xB6);    // Display Function Control
	Write_Cmd_Data(0x0A);
	Write_Cmd_Data(0xA2);
	Write_Cmd_Data(0x27);
	Write_Cmd_Data(0x00);

	Write_Cmd(0xb7); //Entry mode
	Write_Cmd_Data(0x07);


 	Write_Cmd(0xF2);    // 3Gamma Function Disable
	Write_Cmd_Data(0x08);

 	Write_Cmd(0x26);    //Gamma curve selected
	Write_Cmd_Data(0x01);


	Write_Cmd(0xE0); //positive gamma correction
	Write_Cmd_Data(0x1f);
	Write_Cmd_Data(0x1a);
	Write_Cmd_Data(0x18);
	Write_Cmd_Data(0x0a);
	Write_Cmd_Data(0x0f);
	Write_Cmd_Data(0x06);
	Write_Cmd_Data(0x45);
	Write_Cmd_Data(0x87);
	Write_Cmd_Data(0x32);
	Write_Cmd_Data(0x0a);
	Write_Cmd_Data(0x07);
	Write_Cmd_Data(0x02);
	Write_Cmd_Data(0x07);
	Write_Cmd_Data(0x05);
	Write_Cmd_Data(0x00);

	Write_Cmd(0xE1); //negamma correction
	Write_Cmd_Data(0x00);
	Write_Cmd_Data(0x25);
	Write_Cmd_Data(0x27);
	Write_Cmd_Data(0x05);
	Write_Cmd_Data(0x10);
	Write_Cmd_Data(0x09);
	Write_Cmd_Data(0x3a);
	Write_Cmd_Data(0x78);
	Write_Cmd_Data(0x4d);
	Write_Cmd_Data(0x05);
	Write_Cmd_Data(0x18);
	Write_Cmd_Data(0x0d);
	Write_Cmd_Data(0x38);
	Write_Cmd_Data(0x3a);
	Write_Cmd_Data(0x1f);

 	Write_Cmd(0x11);    //Exit Sleep
 	delay_ms(120);
 	Write_Cmd(0x29);    //Display on
 	delay_ms(50);
}
