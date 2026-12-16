// HAVE_GETRESGID : BUILD2_AUTOCONF_LIBC_VERSION

#ifndef BUILD2_AUTOCONF_LIBC_VERSION
#  error BUILD2_AUTOCONF_LIBC_VERSION appears to be conditionally included
#endif

#undef HAVE_GETRESGID

/* Check for the getresgid() function.
 *
 * Available on Linux/glibc 2.3.2 if _GNU_SOURCE is defined, FreeBSD 4.0, and
 * OpenBSD 3.3. Not available on NetBSD, Mac OS, or Windows including MinGW.
 */
#if (BUILD2_AUTOCONF_GLIBC_PREREQ(2, 3) && defined(_GNU_SOURCE)) || \
    BUILD2_AUTOCONF_FREEBSD_PREREQ(4, 0)                         || \
    BUILD2_AUTOCONF_OPENBSD_PREREQ(200305)
#  define HAVE_GETRESGID 1
#endif
