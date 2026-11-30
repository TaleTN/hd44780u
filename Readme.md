# HD44780U CGROM

C/C++ headers and binaries containing the HD44780UA00 and HD44780UB04
character generator ROM tables.

## Usage

See [`hello_world.c`](hello_world.c), [`hd44780u_a00.c`](hd44780u_a00.c),
and [`hd44780u_b04.c`](hd44780u_b04.c).

```
X       X                 X X         X X                             
X       X                   X           X                             
X       X     X X X         X           X         X X X               
X X X X X   X       X       X           X       X       X             
X       X   X X X X X       X           X       X       X     X X     
X       X   X               X           X       X       X       X     
X       X     X X X       X X X       X X X       X X X       X       
                                                                      
                                      X X               X 
                                        X               X 
X       X     X X X     X   X X         X         X X   X 
X       X   X       X   X X     X       X       X     X X 
X   X   X   X       X   X               X       X       X 
X   X   X   X       X   X               X       X       X 
  X   X       X X X     X             X X X       X X X X 
```

## License

Copyright &copy; 2026 Theo Niessink &lt;theo@taletn.com&gt;  
This work is free. You can redistribute it and/or modify it under the
terms of the Do What The Fuck You Want To Public License, Version 2,
as published by Sam Hocevar. See http://www.wtfpl.net/ for more details.
