// HAVE_SYS_TYPES_H : BUILD2_AUTOCONF_LIBC_VERSION

#ifndef BUILD2_AUTOCONF_LIBC_VERSION
#  error BUILD2_AUTOCONF_LIBC_VERSION appears to be conditionally included
#endif

#undef HAVE_SYS_TYPES_H

/* Check for the <sys/types.h> header.
 *
 * Part of POSIX.1. Available on Linux, FreeBSD, OpenBSD, NetBSD, Mac OS,
 * Solaris, and Windows including MinGW.
 */
#if defined(__linux__)             || \
    defined(__FreeBSD__)           || \
    defined(__OpenBSD__)           || \
    defined(__NetBSD__)            || \
    defined(BUILD2_AUTOCONF_MACOS) || \
    defined(_WIN32)                || \
    ((defined(__sun) && defined(__SVR4)) || defined(__sun__))
#  define HAVE_SYS_TYPES_H 1
#endif
