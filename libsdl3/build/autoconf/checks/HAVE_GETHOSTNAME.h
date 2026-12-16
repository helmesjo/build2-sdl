// HAVE_GETHOSTNAME : BUILD2_AUTOCONF_LIBC_VERSION

#ifndef BUILD2_AUTOCONF_LIBC_VERSION
#  error BUILD2_AUTOCONF_LIBC_VERSION appears to be conditionally included
#endif

#undef HAVE_GETHOSTNAME

/* Check for the gethostname() function.
 *
 * Available on Linux/glibc, FreeBSD, OpenBSD, NetBSD, Mac OS, Solaris, Cygwin,
 * and Windows including MinGW. Note that on Windows it is declared in
 * <winsock2.h> and provided by the Winsock library (ws2_32).
 */
#if BUILD2_AUTOCONF_GLIBC_PREREQ(2, 0)     || \
    BUILD2_AUTOCONF_FREEBSD_PREREQ(1, 0)   || \
    BUILD2_AUTOCONF_OPENBSD_PREREQ(199510) || \
    BUILD2_AUTOCONF_NETBSD_PREREQ(1, 0)    || \
    defined(BUILD2_AUTOCONF_MACOS)         || \
    defined(_WIN32)                        || \
    defined(__CYGWIN__)                    || \
    ((defined(__sun) && defined(__SVR4)) || defined(__sun__))
#  define HAVE_GETHOSTNAME 1
#endif
