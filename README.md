# Overview
This is being tested on a pre-made distro (arch specifically) and therefore assumes that some packages (gettext, ninja, meson etc) are installed by default or are otherwise already installed. If you have somehow made a distro without it, or are not on linux, good luck. This package manager has NOT been tested with musl libc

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

* Flatpak will NOT work as most of the dependencies are not written (aside from pkgconf, fuse, bison, ostree), however it can still be installed if all of the deps. are installed through the system's default package manager

# Base dependencies for the Package Manager
* Meson, Ninja (for now): for building certain packages
* glib2-devel (at least for arch): for building ostree
* curl: for downloading packages
* gcc: for building the PM and apps
* make
* CMAKE (not required as of yet, but will be one day, i will try and add it eventually)
