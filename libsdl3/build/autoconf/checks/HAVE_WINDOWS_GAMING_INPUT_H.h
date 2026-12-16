// HAVE_WINDOWS_GAMING_INPUT_H : BUILD2_AUTOCONF_LIBC_VERSION

#ifndef BUILD2_AUTOCONF_LIBC_VERSION
#  error BUILD2_AUTOCONF_LIBC_VERSION appears to be conditionally included
#endif

#undef HAVE_WINDOWS_GAMING_INPUT_H

/* Check for the <windows.gaming.input.h> header.
 * <windows.gaming.input.h> declares the Windows Runtime Windows.Gaming.Input
 * API.
 *
 * Available on Windows including MinGW (since Mingw-w64 11.0). With MSVC it is
 * part of the Windows 10 SDK. Not available on Linux/glibc or Mac OS.
 */
#if defined(_MSC_VER) || \
    BUILD2_AUTOCONF_MINGW_PREREQ(11, 0)
#  define HAVE_WINDOWS_GAMING_INPUT_H 1
#endif
