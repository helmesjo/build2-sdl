// HAVE_ICONV : BUILD2_AUTOCONF_LIBC_VERSION

#ifndef BUILD2_AUTOCONF_LIBC_VERSION
#  error BUILD2_AUTOCONF_LIBC_VERSION appears to be conditionally included
#endif

#undef HAVE_ICONV

// NOTE: keep consistent with HAVE_ICONV_H.

/* Check for the iconv() function.
 * iconv_open(), iconv(), and iconv_close() convert between character
 * encodings.
 *
 * Available on Linux/glibc 2.1, FreeBSD 10.0, NetBSD 2.0, and Mac OS (in the
 * separate libiconv library). Not available on OpenBSD (except as a
 * third-party package) or Windows including MinGW.
 */
#if BUILD2_AUTOCONF_GLIBC_PREREQ(2, 1)    || \
    BUILD2_AUTOCONF_FREEBSD_PREREQ(10, 0) || \
    BUILD2_AUTOCONF_NETBSD_PREREQ(2, 0)   || \
    defined(BUILD2_AUTOCONF_MACOS)
#  define HAVE_ICONV 1
#endif
