/* Copyright (C) 2026 Theo Niessink <theo@taletn.com>
This work is free. You can redistribute it and/or modify it under the
terms of the Do What The Fuck You Want To Public License, Version 2,
as published by Sam Hocevar. See http://www.wtfpl.net/ for more details. */

#include <stdio.h>

typedef struct
{
	char ram_5x8[16][16];
	char rom_5x8[208][16];
	char rom_5x10[32][16];
}
cgrom_t;

static const cgrom_t cgrom =
{
	{ 0 },
	#include "hd44780u_b04.h"
};

int main(const int argc, const char* const* const argv)
{
	FILE* const fp = fopen("hd44780u_b04.bin", "wb");
	if (!fp) return 1;

	const int err = fwrite(&cgrom, 1, sizeof(cgrom), fp) != sizeof(cgrom);
	fclose(fp);

	return err;
}
