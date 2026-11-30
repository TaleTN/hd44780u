/* Copyright (C) 2026 Theo Niessink <theo@taletn.com>
This work is free. You can redistribute it and/or modify it under the
terms of the Do What The Fuck You Want To Public License, Version 2,
as published by Sam Hocevar. See http://www.wtfpl.net/ for more details. */

#include <stdio.h>
#include <string.h>

/* Define to use pre-rendered 5-dot line patterns. */
/* #define LCD_PRERENDER */

typedef struct
{
	char ram_5x8[8][8];
}
lcd_cgram_t;

typedef struct
{
	char rom_5x8[208][7];
	char rom_5x10[32][10];
}
lcd_cgrom_t;

static const lcd_cgrom_t lcd_cgrom =
{
	#include "hd44780u_a00.h"
};

#ifdef LCD_PRERENDER

static const char lcd_prerender[32][12] =
{
	/* 0x00 */ "          ",
	/* 0x01 */ "        X ",
	/* 0x02 */ "      X   ",
	/* 0x03 */ "      X X ",
	/* 0x04 */ "    X     ",
	/* 0x05 */ "    X   X ",
	/* 0x06 */ "    X X   ",
	/* 0x07 */ "    X X X ",
	/* 0x08 */ "  X       ",
	/* 0x09 */ "  X     X ",
	/* 0x0A */ "  X   X   ",
	/* 0x0B */ "  X   X X ",
	/* 0x0C */ "  X X     ",
	/* 0x0D */ "  X X   X ",
	/* 0x0E */ "  X X X   ",
	/* 0x0F */ "  X X X X ",
	/* 0x10 */ "X         ",
	/* 0x11 */ "X       X ",
	/* 0x12 */ "X     X   ",
	/* 0x13 */ "X     X X ",
	/* 0x14 */ "X   X     ",
	/* 0x15 */ "X   X   X ",
	/* 0x16 */ "X   X X   ",
	/* 0x17 */ "X   X X X ",
	/* 0x18 */ "X X       ",
	/* 0x19 */ "X X     X ",
	/* 0x1A */ "X X   X   ",
	/* 0x1B */ "X X   X X ",
	/* 0x1C */ "X X X     ",
	/* 0x1D */ "X X X   X ",
	/* 0x1E */ "X X X X   ",
	/* 0x1F */ "X X X X X "
}};

#endif // LCD_PRERENDER

lcd_cgram_t lcd_cgram = { 0 };
int lcd_height = 8 /* or 10 */;

const char* lcd_getchar(const int ch, int* const height)
{
	const unsigned char code = (unsigned char)ch;

	const int is_ram = code < 0x10;
	const int is_5x10 = code >= 0xE0;

	const char* const pattern = is_ram ? lcd_cgram.ram_5x8[0] : lcd_cgrom.rom_5x8[0];
	size_t ofs = (code - 0x10) * sizeof(lcd_cgrom.rom_5x8[0]);

	const size_t ram = (code & 0x07) * sizeof(lcd_cgram.ram_5x8[0]);
	const size_t ext = (code - 0xE0) * (sizeof(lcd_cgrom.rom_5x10[0]) - sizeof(lcd_cgrom.rom_5x8[0]));

	ofs += is_5x10 ? ext : 0;
	ofs = is_ram ? ram : ofs;

	*height = is_5x10 ? 10 : 7;
	return &pattern[ofs];
}

#ifndef LCD_PRERENDER

char* lcd_renderline(char* const buf, int line)
{
	char* ptr = buf;

	short blank, dot;
	int x;

	memcpy(&blank, "  ", 2);
	memcpy(&dot, "X ", 2);

	for (x = 0; x < 5; ++x)
	{
		memcpy(ptr, line & 0x10 ? &dot : &blank, 2);

		line <<= 1;
		ptr += 2;
	}

	*ptr = 0;

	return buf;
}

#else

char* lcd_renderline(char* const buf, const int line)
{
	return memcpy(buf, lcd_prerender[line & 0x1F], 11);
}

#endif // LCD_PRERENDER

int lcd_putchar(const int ch)
{
	#ifndef LCD_PRERENDER
	char buf[12];
	#endif

	int y, h;
	const unsigned char* pattern = lcd_getchar(ch, &h);

	h = h > lcd_height ? lcd_height : h;

	for (y = 0; y < h; ++y)
	{
		const int line = pattern[y];

		#ifndef LCD_PRERENDER
		puts(lcd_renderline(buf, line));
		#else
		puts(lcd_prerender[line & 0x1F]);
		#endif
	}

	#ifndef LCD_PRERENDER
	pattern = memset(buf, ' ', 8);
	memcpy(&buf[8], "  \0", 4);
	#else
	pattern = lcd_prerender[0];
	#endif

	for (; y < lcd_height; ++y)
	{
		puts(pattern);
	}

	return ch;
}

int lcd_puts(const char* const str)
{
	char buf[14];

	const size_t len = strlen(str);
	int y;

	for (y = 0; y < lcd_height; ++y)
	{
		size_t i;

		for (i = 0; i < len;)
		{
			int h;
			const unsigned char* const pattern = lcd_getchar(str[i], &h);

			const int line = pattern[y];

			#ifndef LCD_PRERENDER
			if (y < h)
				lcd_renderline(buf, line);
			else
				memset(buf, ' ', 12);
			#else
			memcpy(buf, lcd_prerender[(y < h ? line : 0) & 0x1F], 12);
			#endif

			memcpy(&buf[10], ++i < len ? "  \0" : "\n\0\0", 4);
			fputs(buf, stdout);
		}
	}

	return 0;
}

int main(const int argc, const char* const* const argv)
{
	lcd_puts("Hello,");
	lcd_puts("world");
}
