# What we have
* Installing
* Dependency resolution ONLY if package has a single dependency
* Removing
* get author of package

# How to Install
1) Clone and go into directory
2) gcc -o witch witch.c utils/*.c
3) sudo mkdir /var/lib/witch
4) sudo mkdir /usr/ports OR copy ports folder directly to /usr

# Important
USE AT YOUR OWN RISK!!! 
This is not thoroughly tested, and though it works with hello, nano, and ncurses.
If you already have ncurses installed, it can cause issues down the line if you have important applications running an older version of ncurses. Tested and working (though not technically recommended) on opensuse tumbleweed
# Also Important
The main portion was copied from tony btw's tutorial, though with a few small changes that were necessary in my testing on Ubuntu.
However, the author command and dependency resolution were my own additions.
Thank you tony for bringing me to the top of the dunning krueger curve.
