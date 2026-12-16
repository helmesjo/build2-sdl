// HAVE_SIGNAL_H : BUILD2_AUTOCONF_LIBC_VERSION

#ifndef BUILD2_AUTOCONF_LIBC_VERSION
#  error BUILD2_AUTOCONF_LIBC_VERSION appears to be conditionally included
#endif

#undef HAVE_SIGNAL_H

/* Check for the <signal.h> header.
 *
 * Part of ISO C90 (and available since Version 3 AT&T UNIX). Available on
 * Linux, FreeBSD, OpenBSD, NetBSD, Mac OS, Solaris, and Windows including
 * MinGW.
 */
#if defined(__linux__)             || \
    defined(__FreeBSD__)           || \
    defined(__OpenBSD__)           || \
    defined(__NetBSD__)            || \
    defined(BUILD2_AUTOCONF_MACOS) || \
    defined(_WIN32)                || \
    ((defined(__sun) && defined(__SVR4)) || defined(__sun__))
#  define HAVE_SIGNAL_H 1
#endif
