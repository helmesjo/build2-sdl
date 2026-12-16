// HAVE_ROAPI_H : BUILD2_AUTOCONF_LIBC_VERSION

#ifndef BUILD2_AUTOCONF_LIBC_VERSION
#  error BUILD2_AUTOCONF_LIBC_VERSION appears to be conditionally included
#endif

#undef HAVE_ROAPI_H

/* Check for the <roapi.h> header.
 * <roapi.h> declares the Windows Runtime activation API.
 *
 * Available on Windows including MinGW (since Mingw-w64 3.0). With MSVC it is
 * part of the Windows 8 SDK. Not available on Linux/glibc or Mac OS.
 */
#if defined(_MSC_VER) || \
    BUILD2_AUTOCONF_MINGW_PREREQ(3, 0)
#  define HAVE_ROAPI_H 1
#endif
