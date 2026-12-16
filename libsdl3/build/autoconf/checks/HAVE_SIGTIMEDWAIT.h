// HAVE_SIGTIMEDWAIT : BUILD2_AUTOCONF_LIBC_VERSION

#ifndef BUILD2_AUTOCONF_LIBC_VERSION
#  error BUILD2_AUTOCONF_LIBC_VERSION appears to be conditionally included
#endif

#undef HAVE_SIGTIMEDWAIT

/* Check for the sigtimedwait() function.
 *
 * Available on Linux/glibc 2.1, FreeBSD 5.0, and NetBSD 2.0. Not available on
 * OpenBSD, Mac OS, or Windows including MinGW.
 */
#if BUILD2_AUTOCONF_GLIBC_PREREQ(2, 1)   || \
    BUILD2_AUTOCONF_FREEBSD_PREREQ(5, 0) || \
    BUILD2_AUTOCONF_NETBSD_PREREQ(2, 0)
#  define HAVE_SIGTIMEDWAIT 1
#endif
