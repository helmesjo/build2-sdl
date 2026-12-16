// HAVE_ISNANF : BUILD2_AUTOCONF_LIBC_VERSION

#ifndef BUILD2_AUTOCONF_LIBC_VERSION
#  error BUILD2_AUTOCONF_LIBC_VERSION appears to be conditionally included
#endif

#undef HAVE_ISNANF

/* Check for the isnanf() function.
 * isnanf() is a legacy BSD function that tests whether a float value is NaN
 * (superseded by the ISO C99 isnan() macro).
 *
 * Available on Linux/glibc, FreeBSD, OpenBSD 4.4, and NetBSD 1.5. Not
 * available on Mac OS or Windows including MinGW (which only provides
 * _isnanf()).
 *
 * Note that glibc only declares it if __USE_MISC is defined (normally via
 * _DEFAULT_SOURCE or _GNU_SOURCE).
 */
#if defined(__FreeBSD__)                   || \
    BUILD2_AUTOCONF_OPENBSD_PREREQ(200811) || \
    BUILD2_AUTOCONF_NETBSD_PREREQ(1, 5)
#  define HAVE_ISNANF 1
#elif BUILD2_AUTOCONF_GLIBC_PREREQ(2, 0)
#  include <features.h> /* __USE_MISC */
#  ifdef __USE_MISC
#    define HAVE_ISNANF 1
#  endif
#endif
