// HAVE_WCSLCPY : BUILD2_AUTOCONF_LIBC_VERSION

#ifndef BUILD2_AUTOCONF_LIBC_VERSION
#  error BUILD2_AUTOCONF_LIBC_VERSION appears to be conditionally included
#endif

#undef HAVE_WCSLCPY

// NOTE: keep consistent with HAVE_WCSLCAT.

/* Check for the wcslcpy() function.
 *
 * Part of POSIX.1-2024. Available on FreeBSD 4.4, OpenBSD 3.8, NetBSD 1.6, Mac
 * OS, and Linux/glibc 2.38. Not available on Windows including MinGW.
 *
 * Note that glibc only declares it if __USE_MISC is defined (normally via
 * _DEFAULT_SOURCE or _GNU_SOURCE).
 */
#if BUILD2_AUTOCONF_FREEBSD_PREREQ(4, 4)   || \
    BUILD2_AUTOCONF_OPENBSD_PREREQ(200511) || \
    BUILD2_AUTOCONF_NETBSD_PREREQ(1, 6)    || \
    defined(__APPLE__)
#  define HAVE_WCSLCPY 1
#elif BUILD2_AUTOCONF_GLIBC_PREREQ(2, 38)
#  include <features.h> /* __USE_MISC */
#  ifdef __USE_MISC
#    define HAVE_WCSLCPY 1
#  endif
#endif
