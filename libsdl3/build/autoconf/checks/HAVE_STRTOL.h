// HAVE_STRTOL : BUILD2_AUTOCONF_LIBC_VERSION

#ifndef BUILD2_AUTOCONF_LIBC_VERSION
#  error BUILD2_AUTOCONF_LIBC_VERSION appears to be conditionally included
#endif

#undef HAVE_STRTOL

/* Check for the strtol() function.
 *
 * Part of ISO C90. Available on FreeBSD, OpenBSD, NetBSD, Mac OS, Linux/glibc
 * 1.90, and Windows including MinGW.
 */
#if defined(__FreeBSD__)                || \
    defined(__OpenBSD__)                || \
    defined(__NetBSD__)                 || \
    defined(BUILD2_AUTOCONF_MACOS)      || \
    BUILD2_AUTOCONF_GLIBC_PREREQ(1, 90) || \
    defined(_WIN32)
#  define HAVE_STRTOL 1
#endif
