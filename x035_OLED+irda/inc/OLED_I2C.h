/* Rinky-Dink Electronics library STM-32 OLED_128x64 repair by liftoman */

#ifndef OLED_I2C_h
#define OLED_I2C_h

#define SSD1306_ADDR 0x3C // 0x3C

#define LEFT 0
#define RIGHT 9999
#define CENTER 9998

#define SSD1306_COMMAND 0x00
#define SSD1306_DATA 0xC0
#define SSD1306_DATA_CONTINUE 0x40

#define RST_NOT_IN_USE 255

// SSD1306 Commandset
// ------------------
// Fundamental Commands
#define SSD1306_SET_CONTRAST_CONTROL 0x81
#define SSD1306_DISPLAY_ALL_ON_RESUME 0xA4
#define SSD1306_DISPLAY_ALL_ON 0xA5
#define SSD1306_NORMAL_DISPLAY 0xA6
#define SSD1306_INVERT_DISPLAY 0xA7
#define SSD1306_DISPLAY_OFF 0xAE
#define SSD1306_DISPLAY_ON 0xAF
#define SSD1306_NOP 0xE3
// Scrolling Commands
#define SSD1306_HORIZONTAL_SCROLL_RIGHT 0x26
#define SSD1306_HORIZONTAL_SCROLL_LEFT 0x27
#define SSD1306_HORIZONTAL_SCROLL_VERTICAL_AND_RIGHT 0x29
#define SSD1306_HORIZONTAL_SCROLL_VERTICAL_AND_LEFT 0x2A
#define SSD1306_DEACTIVATE_SCROLL 0x2E
#define SSD1306_ACTIVATE_SCROLL 0x2F
#define SSD1306_SET_VERTICAL_SCROLL_AREA 0xA3
// Addressing Setting Commands
#define SSD1306_SET_LOWER_COLUMN 0x00
#define SSD1306_SET_HIGHER_COLUMN 0x10
#define SSD1306_MEMORY_ADDR_MODE 0x20
#define SSD1306_SET_COLUMN_ADDR 0x21
#define SSD1306_SET_PAGE_ADDR 0x22
// Hardware Configuration Commands
#define SSD1306_SET_START_LINE 0x40
#define SSD1306_SET_SEGMENT_REMAP 0xA0
#define SSD1306_SET_MULTIPLEX_RATIO 0xA8
#define SSD1306_COM_SCAN_DIR_INC 0xC0
#define SSD1306_COM_SCAN_DIR_DEC 0xC8
#define SSD1306_SET_DISPLAY_OFFSET 0xD3
#define SSD1306_SET_COM_PINS 0xDA
#define SSD1306_CHARGE_PUMP 0x8D
// Timing & Driving Scheme Setting Commands
#define SSD1306_SET_DISPLAY_CLOCK_DIV_RATIO 0xD5
#define SSD1306_SET_PRECHARGE_PERIOD 0xD9
#define SSD1306_SET_VCOM_DESELECT 0xDB

#define cbi(reg, bitmask) *reg &= ~bitmask
#define sbi(reg, bitmask) *reg |= bitmask
#define pulseClock     \
	cbi(P_SCK, B_SCK); \
	asm("nop");        \
	sbi(P_SCK, B_SCK)

#define fontbyte(x) cfont.font[x]
#define bitmapbyte(x) bitmap[x]

#define bitmapdatatype unsigned char *

// #include "Arduino.h"
// #include "Wire.h"

#include "string.h"
#include "stdlib.h"
#include "stdio.h"
#include "soft_i2c.h"

struct _current_font
{
	uint8_t *font;
	uint8_t x_size;
	uint8_t y_size;
	uint8_t offset;
	uint8_t numchars;
	uint8_t inverted;
};

class OLED
{
public:
	// uint8_t data_pin, uint8_t sclk_pin
	OLED(uint8_t ADDR);
	void begin();
	void update();
	void update(uint8_t o_ADDR);
	void update_32();
	void setBrightness(uint8_t value);
	void clrScr();
	void fillScr();
	void invert(bool mode);
	void setPixel(uint16_t x, uint16_t y);
	void clrPixel(uint16_t x, uint16_t y);
	void invPixel(uint16_t x, uint16_t y);
	void invertText(bool mode);
	void print(char *st, int x, int y);
	/* void	print(String st, int x, int y); */
	void printNumI(long num, int x, int y, int length = 0, char filler = ' ');
	// void	printNumF(double num, byte dec, int x, int y, char divider='.', int length=0, char filler=' ');
	void printNumF(double num, int dec, int x, int y, char divider = '.', int length = 0, char filler = ' ');
	void setFont(uint8_t *font);
	void drawBitmap(int x, int y, uint8_t *bitmap, int sx, int sy);
	void drawLine(int x1, int y1, int x2, int y2);
	void clrLine(int x1, int y1, int x2, int y2);
	void drawRect(int x1, int y1, int x2, int y2);
	void clrRect(int x1, int y1, int x2, int y2);
	void drawRoundRect(int x1, int y1, int x2, int y2);
	void clrRoundRect(int x1, int y1, int x2, int y2);
	void drawCircle(int x, int y, int radius);
	void clrCircle(int x, int y, int radius);

protected:
	uint8_t _ADDR;
	_current_font cfont;
	uint8_t scrbuf[1024];

	void _print_char(unsigned char c, int x, int row);
	void _convert_float(char *buf, double num, int width, uint8_t prec);
	void drawHLine(int x, int y, int l);
	void clrHLine(int x, int y, int l);
	void drawVLine(int x, int y, int l);
	void clrVLine(int x, int y, int l);

	void _initTWI();
	void _sendTWIcommand(uint8_t value);
	void _sendTWIcommands(uint8_t *value, uint8_t lengh);
};

#endif