// HAVE_DXGI1_5_H : BUILD2_AUTOCONF_LIBC_VERSION

#ifndef BUILD2_AUTOCONF_LIBC_VERSION
#  error BUILD2_AUTOCONF_LIBC_VERSION appears to be conditionally included
#endif

#undef HAVE_DXGI1_5_H

/* Check for the <dxgi1_5.h> header.
 * <dxgi1_5.h> declares the DXGI 1.5 (DirectX Graphics Infrastructure)
 * interfaces.
 *
 * Available on Windows including MinGW (since Mingw-w64 6.0). With MSVC it is
 * part of the Windows 10 SDK. Not available on Linux/glibc or Mac OS.
 */
#if defined(_MSC_VER) || \
    BUILD2_AUTOCONF_MINGW_PREREQ(6, 0)
#  define HAVE_DXGI1_5_H 1
#endif
