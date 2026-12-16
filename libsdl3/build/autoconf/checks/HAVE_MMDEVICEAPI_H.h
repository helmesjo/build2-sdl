// HAVE_MMDEVICEAPI_H : BUILD2_AUTOCONF_LIBC_VERSION

#ifndef BUILD2_AUTOCONF_LIBC_VERSION
#  error BUILD2_AUTOCONF_LIBC_VERSION appears to be conditionally included
#endif

#undef HAVE_MMDEVICEAPI_H

/* Check for the <mmdeviceapi.h> header.
 * <mmdeviceapi.h> declares the Core Audio multimedia device enumeration API.
 *
 * Available on Windows including MinGW (since Mingw-w64 2.0). Not available on
 * Linux/glibc or Mac OS.
 */
#if defined(_MSC_VER) || \
    BUILD2_AUTOCONF_MINGW_PREREQ(2, 0)
#  define HAVE_MMDEVICEAPI_H 1
#endif
