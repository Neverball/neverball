# Neverball

## Requirements

| Name      |                                        |
| --------- | -------------------------------------- |
| SDL 2.0   | https://github.com/libsdl-org/SDL      |
| SDL2_ttf  | https://github.com/libsdl-org/SDL_ttf  |
| libvorbis | https://xiph.org/vorbis                |
| libpng    | https://libpng.org/pub/png/libpng.html |
| libjpeg   | https://ijg.org                        |
| libcurl   | optional, see below                    |
| libintl   | optional, see below                    |

## Compilation

Under Unix and Linux, simply run:

```shell
make
```

Under Windows, install the MSYS2 environment and run:

```shell
make
```

When things don't work, read the compiler output starting from the top - this will tell you if you're missing a library or a tool.

## Optional features

Optional features can be enabled at compile time by passing one or more additional arguments to `make`. Most of these features require additional libraries to be installed.

### `make ENABLE_NLS=0`

Native language support.  This is  enabled by default. Requires an
additional library on non-GLIBC systems.

Library | URL
--------|----
libintl | http://www.gnu.org/software/gettext/

### `make ENABLE_FETCH=curl`

Use `libcurl` for downloading addons. This is enabled by default. Set
this to any other value (e.g., ENABLE_FETCH=0) to disable downloads.

Library | URL
--------|----
libcurl | https://curl.se/libcurl/

### `make ENABLE_HMD=openhmd`

Head-mounted display support (including the Oculus Rift).

Library | URL
--------|----
OpenHMD | http://openhmd.net/

### `make ENABLE_HMD=libovr`

Oculus Rift support.

Library | URL
--------|----
Oculus SDK | https://developer.oculusvr.com/

### `make ENABLE_RADIANT_CONSOLE=1`

Map compiler output to Radiant console.

Library | URL
--------|----
SDL2_net | http://www.libsdl.org/projects/SDL_net/


## Installation

By default, an uninstalled build may be executed in place. A system-wide installation on Linux would probably copy the game to `/opt/neverball`.

## Distribution

The `dist` folder contains some miscellaneous files:

- `.desktop` files
- high resolution icons in PNG, SVG and ICO formats

