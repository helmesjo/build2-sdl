// HAVE_INOTIFY_INIT1 : BUILD2_AUTOCONF_LIBC_VERSION

#ifndef BUILD2_AUTOCONF_LIBC_VERSION
#  error BUILD2_AUTOCONF_LIBC_VERSION appears to be conditionally included
#endif

#undef HAVE_INOTIFY_INIT1

/* Check for the inotify_init1() function.
 *
 * Available on Linux/glibc 2.9 and FreeBSD 15.0. Not available on Mac OS or
 * Windows including MinGW.
 */
#if BUILD2_AUTOCONF_GLIBC_PREREQ(2, 9) || \
    BUILD2_AUTOCONF_FREEBSD_PREREQ(15, 0)
#  define HAVE_INOTIFY_INIT1 1
#endif
