// HAVE_BCOPY : BUILD2_AUTOCONF_LIBC_VERSION

#ifndef BUILD2_AUTOCONF_LIBC_VERSION
#  error BUILD2_AUTOCONF_LIBC_VERSION appears to be conditionally included
#endif

#undef HAVE_BCOPY

/* Check for the bcopy() function.
 * bcopy() is a legacy BSD function that copies a memory area (removed in
 * POSIX.1-2008 in favor of memmove()).
 *
 * Available on Linux/glibc, FreeBSD, OpenBSD, NetBSD, and Mac OS. Not
 * available on Windows including MinGW.
 */
#if BUILD2_AUTOCONF_GLIBC_PREREQ(2, 0)     || \
    BUILD2_AUTOCONF_FREEBSD_PREREQ(1, 0)   || \
    BUILD2_AUTOCONF_OPENBSD_PREREQ(199510) || \
    BUILD2_AUTOCONF_NETBSD_PREREQ(1, 0)    || \
    defined(BUILD2_AUTOCONF_MACOS)
#  define HAVE_BCOPY 1
#endif
