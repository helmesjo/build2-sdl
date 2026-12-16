// HAVE_SHELLSCALINGAPI_H : BUILD2_AUTOCONF_LIBC_VERSION

#ifndef BUILD2_AUTOCONF_LIBC_VERSION
#  error BUILD2_AUTOCONF_LIBC_VERSION appears to be conditionally included
#endif

#undef HAVE_SHELLSCALINGAPI_H

/* Check for the <shellscalingapi.h> header.
 * <shellscalingapi.h> declares the per-monitor DPI awareness API.
 *
 * Available on Windows including MinGW (since Mingw-w64 7.0). With MSVC it is
 * part of the Windows 8.1 SDK. Not available on Linux/glibc or Mac OS.
 */
#if defined(_MSC_VER) || \
    BUILD2_AUTOCONF_MINGW_PREREQ(7, 0)
#  define HAVE_SHELLSCALINGAPI_H 1
#endif
