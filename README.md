# Overview
This is being tested on a pre-made distro (arch specifically) and therefore assumes that some packages (gettext, ninja, meson etc) are installed by default or are otherwise already installed. If you have somehow made a distro without it, or are not on linux, good luck. This package manager has NOT been tested with musl libc

# What we have
* Installing (source and bin in the case of ninja)
* Dependency resolution
* Removing
* get author of package

# Issues
* If a dependency build fails, it will still attempt to install the original package. Assuming the makefile is set up properly, however, nothing will end up breaking... theoretically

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

# Base dependencies for the Package Manager that do not exist
* gcc: for building the PM and apps (This will also pull in g++)

## Dependencies not made yet
* Meson: for building certain packages
* curl: for downloading packages (usually pre-installed)
* glib2-devel (at least for arch): for building ostree

## Python modules not made yet
The only one that is installable rn is gi-docgen.
* Python-sphinx (required for a decent amount atm)
