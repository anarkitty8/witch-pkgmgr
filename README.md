# What we have
* Installing
* Dependency resolution
* Removing
* get author of package

# How to Install
1) Clone and go into directory
2) gcc -o witch witch.c utils/*.c
3) sudo mkdir /var/lib/witch
4) sudo mkdir /usr/ports OR copy ports folder directly to /usr

# Important
USE AT YOUR OWN RISK!!! 
This WILL overwrite apps already installed by your package manager and will NOT notify them. Be very careful.
# Also Important
The main portion was copied from tony btw's tutorial, though with a few small changes that were necessary in my testing on Ubuntu.
However, the author command and dependency resolution were my own additions.
Thank you tony for bringing me to the top of the dunning krueger curve, as well assisting me.

* Flatpak will NOT work as most of the dependencies are not written (aside from pkgconf), however it can still be installed if all of the deps. are installed through the system's default package manager
* There are no apps that have multiple dependencies required, though you can add hello to the Pkgfile if you wish to test it.
