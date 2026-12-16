// HAVE_RINDEX : BUILD2_AUTOCONF_LIBC_VERSION

#ifndef BUILD2_AUTOCONF_LIBC_VERSION
#  error BUILD2_AUTOCONF_LIBC_VERSION appears to be conditionally included
#endif

#undef HAVE_RINDEX

/* Check for the rindex() function.
 * rindex() is a legacy BSD equivalent of strrchr() (removed in POSIX.1-2008).
 *
 * Available on Linux/glibc, FreeBSD, OpenBSD, NetBSD, Mac OS, and Solaris. Not
 * available on Windows including MinGW.
 */
#if BUILD2_AUTOCONF_GLIBC_PREREQ(2, 0)     || \
    BUILD2_AUTOCONF_FREEBSD_PREREQ(1, 0)   || \
    BUILD2_AUTOCONF_OPENBSD_PREREQ(199510) || \
    BUILD2_AUTOCONF_NETBSD_PREREQ(1, 0)    || \
    defined(BUILD2_AUTOCONF_MACOS)         || \
    ((defined(__sun) && defined(__SVR4)) || defined(__sun__))
#  define HAVE_RINDEX 1
#endif
