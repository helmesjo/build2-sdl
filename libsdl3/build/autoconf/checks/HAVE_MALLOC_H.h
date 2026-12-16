// HAVE_MALLOC_H : BUILD2_AUTOCONF_LIBC_VERSION

#ifndef BUILD2_AUTOCONF_LIBC_VERSION
#  error BUILD2_AUTOCONF_LIBC_VERSION appears to be conditionally included
#endif

#undef HAVE_MALLOC_H

/* Check for the <malloc.h> header.
 * <malloc.h> declares non-standard memory allocation functions such as
 * alloca() on Windows and mallinfo() on Linux/glibc.
 *
 * Available on Linux/glibc, FreeBSD 13.0 (earlier versions reject it with an
 * error), NetBSD, and Windows including MinGW. Not available on OpenBSD or Mac
 * OS (which provides <malloc/malloc.h> instead).
 */
#if BUILD2_AUTOCONF_GLIBC_PREREQ(2, 0)    || \
    BUILD2_AUTOCONF_FREEBSD_PREREQ(13, 0) || \
    defined(__NetBSD__)                   || \
    defined(_WIN32)
#  define HAVE_MALLOC_H 1
#endif
