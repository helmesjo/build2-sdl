// HAVE_MEMFD_CREATE : BUILD2_AUTOCONF_LIBC_VERSION

#ifndef BUILD2_AUTOCONF_LIBC_VERSION
#  error BUILD2_AUTOCONF_LIBC_VERSION appears to be conditionally included
#endif

#undef HAVE_MEMFD_CREATE

/* Check for the memfd_create() function.
 *
 * Available on Linux/glibc 2.27 if _GNU_SOURCE is defined, FreeBSD 13.0, and
 * NetBSD 11.0. Not available on OpenBSD, Mac OS, or Windows including MinGW.
 */
#if (BUILD2_AUTOCONF_GLIBC_PREREQ(2, 27) && defined(_GNU_SOURCE)) || \
    BUILD2_AUTOCONF_FREEBSD_PREREQ(13, 0)                         || \
    BUILD2_AUTOCONF_NETBSD_PREREQ(11, 0)
#  define HAVE_MEMFD_CREATE 1
#endif
