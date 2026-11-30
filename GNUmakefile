# Copyright (C) 2026 Theo Niessink <theo@taletn.com>
# This work is free. You can redistribute it and/or modify it under the
# terms of the Do What The Fuck You Want To Public License, Version 2,
# as published by Sam Hocevar. See http://www.wtfpl.net/ for more details.

CFLAGS = -O2 -Wall -Wno-pointer-sign

test: hello_world
	./hello_world

hello_world : hello_world.c hd44780u_a00.h
	$(CC) $(CFLAGS) -o $@ hello_world.c

mulcd : hd44780u_a00.bin hd44780u_b04.bin

hd44780u_a00.bin : hd44780u_a00
	./hd44780u_a00

hd44780u_a00 : hd44780u_a00.c hd44780u_a00.h
	$(CC) $(CFLAGS) -o $@ hd44780u_a00.c

hd44780u_b04.bin : hd44780u_b04
	./hd44780u_b04

hd44780u_b04 : hd44780u_b04.c hd44780u_b04.h
	$(CC) $(CFLAGS) -o $@ hd44780u_b04.c

clean :
	rm -f hello_world hd44780u_a00 hd44780u_b04
