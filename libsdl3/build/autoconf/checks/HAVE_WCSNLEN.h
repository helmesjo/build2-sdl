// HAVE_WCSNLEN : BUILD2_AUTOCONF_LIBC_VERSION

#ifndef BUILD2_AUTOCONF_LIBC_VERSION
#  error BUILD2_AUTOCONF_LIBC_VERSION appears to be conditionally included
#endif

#undef HAVE_WCSNLEN

/* Check for the wcsnlen() function.
 *
 * Part of POSIX.1-2008. Available on Linux/glibc 2.1, FreeBSD 8.0, OpenBSD
 * 7.6, NetBSD 8.0, Mac OS 10.7, Solaris, and Windows including MinGW.
 */
#if BUILD2_AUTOCONF_GLIBC_PREREQ(2, 1)     || \
    BUILD2_AUTOCONF_FREEBSD_PREREQ(8, 0)   || \
    BUILD2_AUTOCONF_OPENBSD_PREREQ(202410) || \
    BUILD2_AUTOCONF_NETBSD_PREREQ(8, 0)    || \
    BUILD2_AUTOCONF_MACOS_PREREQ(10, 7)    || \
    defined(_WIN32)                        || \
    ((defined(__sun) && defined(__SVR4)) || defined(__sun__))
#  define HAVE_WCSNLEN 1
#endif
