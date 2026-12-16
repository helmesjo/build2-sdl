# libsdl3 - Cross-platform multimedia C library

This is a `build2` package for the
[`SDL`](https://github.com/libsdl-org/SDL) C library. It provides
cross-platform access to audio, keyboard, mouse, joystick/gamepad, and
graphics hardware, used by games, emulators, and other multimedia
applications.

The library is built for Linux, macOS (Clang only), and Windows. On
Linux, the optional backends (X11, ALSA, PulseAudio, PipeWire, KMS/DRM,
D-Bus, and so on) are enabled when their system development packages
(with their pkg-config files) are installed at build time. They are loaded
at run time, so the library does not link to them. For libraries outside
the compiler's default search paths, add their directory with
`config.cc.loptions=-L<dir>`. The Wayland backend is not supported yet.


## Usage

To start using `libsdl3` in your project, add the following `depends`
value to your `manifest`, adjusting the version constraint as appropriate:

```
depends: libsdl3 ^3.4.12
```

Then import the library in your `buildfile`:

```
import libs = libsdl3%lib{SDL3}
```


## Importable targets

This package provides the following importable targets:

```
lib{SDL3}
```


## Configuration variables

This package provides no configuration variables.
