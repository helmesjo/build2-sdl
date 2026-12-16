// HAVE__EXIT : BUILD2_AUTOCONF_LIBC_VERSION

#ifndef BUILD2_AUTOCONF_LIBC_VERSION
#  error BUILD2_AUTOCONF_LIBC_VERSION appears to be conditionally included
#endif

#undef HAVE__EXIT

/* Check for the _Exit() function.
 *
 * Part of ISO C99. Available on Linux/glibc, FreeBSD 5.0, OpenBSD 3.6, NetBSD
 * 2.0, Mac OS, Solaris, Cygwin, and Windows including MinGW.
 */
#if BUILD2_AUTOCONF_GLIBC_PREREQ(2, 0)     || \
    BUILD2_AUTOCONF_FREEBSD_PREREQ(5, 0)   || \
    BUILD2_AUTOCONF_OPENBSD_PREREQ(200411) || \
    BUILD2_AUTOCONF_NETBSD_PREREQ(2, 0)    || \
    defined(BUILD2_AUTOCONF_MACOS)         || \
    defined(_WIN32)                        || \
    defined(__CYGWIN__)                    || \
    ((defined(__sun) && defined(__SVR4)) || defined(__sun__))
#  define HAVE__EXIT 1
#endif
