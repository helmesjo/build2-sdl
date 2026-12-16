// HAVE_FSEEKO64 : BUILD2_AUTOCONF_LIBC_VERSION

#ifndef BUILD2_AUTOCONF_LIBC_VERSION
#  error BUILD2_AUTOCONF_LIBC_VERSION appears to be conditionally included
#endif

#undef HAVE_FSEEKO64

// NOTE: keep consistent with HAVE_FOPEN64.

/* Check for the fseeko64() function.
 * fseeko64() is part of the transitional large file (LFS) interface.
 *
 * Available on Linux/glibc 2.1 if _LARGEFILE64_SOURCE or _GNU_SOURCE is
 * defined. Not available on Mac OS or Windows including MinGW.
 */
#if BUILD2_AUTOCONF_GLIBC_PREREQ(2, 1) && \
    (defined(_LARGEFILE64_SOURCE) || defined(_GNU_SOURCE))
#  define HAVE_FSEEKO64 1
#endif
