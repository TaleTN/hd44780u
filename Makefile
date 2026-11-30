# Copyright (C) 2026 Theo Niessink <theo@taletn.com>
# This work is free. You can redistribute it and/or modify it under the
# terms of the Do What The Fuck You Want To Public License, Version 2,
# as published by Sam Hocevar. See http://www.wtfpl.net/ for more details.

CFLAGS = /O2 /W3 /D _CRT_SECURE_NO_WARNINGS /nologo

test : hello_world.exe
	hello_world.exe

hello_world.exe : hello_world.c hd44780u_a00.h
	$(CC) $(CFLAGS) hello_world.c

mulcd : hd44780u_a00.bin hd44780u_b04.bin

hd44780u_a00.bin : hd44780u_a00.exe
	hd44780u_a00.exe

hd44780u_a00.exe : hd44780u_a00.c hd44780u_a00.h
	$(CC) $(CFLAGS) hd44780u_a00.c

hd44780u_b04.bin : hd44780u_b04.exe
	hd44780u_b04.exe

hd44780u_b04.exe : hd44780u_b04.c hd44780u_b04.h
	$(CC) $(CFLAGS) hd44780u_b04.c

clean :
	@for %i in (*.obj *.exe) do @if exist %i del %i | echo del %i
