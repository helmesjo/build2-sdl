// HAVE_WCSNCMP : BUILD2_AUTOCONF_LIBC_VERSION

#ifndef BUILD2_AUTOCONF_LIBC_VERSION
#  error BUILD2_AUTOCONF_LIBC_VERSION appears to be conditionally included
#endif

#undef HAVE_WCSNCMP

/* Check for the wcsncmp() function.
 *
 * Part of ISO C95 (Amendment 1 to ISO C90). Available on Linux/glibc, FreeBSD
 * 4.4, OpenBSD 3.8, NetBSD 1.6, Mac OS, Solaris, Cygwin, and Windows including
 * MinGW.
 */
#if BUILD2_AUTOCONF_GLIBC_PREREQ(2, 0)     || \
    BUILD2_AUTOCONF_FREEBSD_PREREQ(4, 4)   || \
    BUILD2_AUTOCONF_OPENBSD_PREREQ(200511) || \
    BUILD2_AUTOCONF_NETBSD_PREREQ(1, 6)    || \
    defined(BUILD2_AUTOCONF_MACOS)         || \
    defined(_WIN32)                        || \
    defined(__CYGWIN__)                    || \
    ((defined(__sun) && defined(__SVR4)) || defined(__sun__))
#  define HAVE_WCSNCMP 1
#endif
