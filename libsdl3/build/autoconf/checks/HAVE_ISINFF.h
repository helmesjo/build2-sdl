// HAVE_ISINFF : BUILD2_AUTOCONF_LIBC_VERSION

#ifndef BUILD2_AUTOCONF_LIBC_VERSION
#  error BUILD2_AUTOCONF_LIBC_VERSION appears to be conditionally included
#endif

#undef HAVE_ISINFF

/* Check for the isinff() function.
 * isinff() is a legacy BSD function that tests whether a float value is
 * infinite (superseded by the ISO C99 isinf() macro).
 *
 * Available on Linux/glibc, OpenBSD 4.4, and NetBSD 1.5. Not available on
 * FreeBSD, Mac OS, or Windows including MinGW.
 *
 * Note that glibc only declares it if __USE_MISC is defined (normally via
 * _DEFAULT_SOURCE or _GNU_SOURCE).
 */
#if BUILD2_AUTOCONF_OPENBSD_PREREQ(200811) || \
    BUILD2_AUTOCONF_NETBSD_PREREQ(1, 5)
#  define HAVE_ISINFF 1
#elif BUILD2_AUTOCONF_GLIBC_PREREQ(2, 0)
#  include <features.h> /* __USE_MISC */
#  ifdef __USE_MISC
#    define HAVE_ISINFF 1
#  endif
#endif
