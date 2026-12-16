// HAVE_FDATASYNC : BUILD2_AUTOCONF_LIBC_VERSION

#ifndef BUILD2_AUTOCONF_LIBC_VERSION
#  error BUILD2_AUTOCONF_LIBC_VERSION appears to be conditionally included
#endif

#undef HAVE_FDATASYNC

/* Check for the fdatasync() function.
 *
 * Available on Linux/glibc, FreeBSD 11.1, OpenBSD 5.4, and NetBSD 1.4. Not
 * available on Mac OS (not declared) or Windows including MinGW.
 */
#if BUILD2_AUTOCONF_GLIBC_PREREQ(2, 0)     || \
    BUILD2_AUTOCONF_FREEBSD_PREREQ(11, 1)  || \
    BUILD2_AUTOCONF_OPENBSD_PREREQ(201311) || \
    BUILD2_AUTOCONF_NETBSD_PREREQ(1, 4)
#  define HAVE_FDATASYNC 1
#endif
