// HAVE_STRNSTR : BUILD2_AUTOCONF_LIBC_VERSION

#ifndef BUILD2_AUTOCONF_LIBC_VERSION
#  error BUILD2_AUTOCONF_LIBC_VERSION appears to be conditionally included
#endif

#undef HAVE_STRNSTR

/* Check for the strnstr() function.
 * strnstr() locates a substring in a length-limited string.
 *
 * Available on FreeBSD 4.5, NetBSD 8.0, and Mac OS. Not available on
 * Linux/glibc, OpenBSD, or Windows including MinGW.
 */
#if BUILD2_AUTOCONF_FREEBSD_PREREQ(4, 5) || \
    BUILD2_AUTOCONF_NETBSD_PREREQ(8, 0)  || \
    defined(__APPLE__)
#  define HAVE_STRNSTR 1
#endif
