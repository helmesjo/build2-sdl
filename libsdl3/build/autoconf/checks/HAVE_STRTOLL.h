// HAVE_STRTOLL : BUILD2_AUTOCONF_LIBC_VERSION

#ifndef BUILD2_AUTOCONF_LIBC_VERSION
#  error BUILD2_AUTOCONF_LIBC_VERSION appears to be conditionally included
#endif

#undef HAVE_STRTOLL

/* Check for the strtoll() function.
 *
 * Part of ISO C99. Available on OpenBSD (around 2.7), FreeBSD (around 4.0),
 * NetBSD (around 1.5), Mac OS (around 10.0), Linux/glibc 1.90, and Windows
 * including MinGW (with MSVC since Visual Studio 2013).
 */
#if BUILD2_AUTOCONF_OPENBSD_PREREQ(200015) || \
    BUILD2_AUTOCONF_FREEBSD_PREREQ(4, 0)   || \
    BUILD2_AUTOCONF_NETBSD_PREREQ(1, 5)    || \
    BUILD2_AUTOCONF_MACOS_PREREQ(10, 0)    || \
    BUILD2_AUTOCONF_GLIBC_PREREQ(1, 90)    || \
    defined(_WIN32)
#  define HAVE_STRTOLL 1
#endif
