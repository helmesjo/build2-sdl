// HAVE_SEM_TIMEDWAIT : BUILD2_AUTOCONF_LIBC_VERSION

#ifndef BUILD2_AUTOCONF_LIBC_VERSION
#  error BUILD2_AUTOCONF_LIBC_VERSION appears to be conditionally included
#endif

#undef HAVE_SEM_TIMEDWAIT

/* Check for the sem_timedwait() function.
 *
 * Available on Linux/glibc 2.2, FreeBSD 5.0, OpenBSD 5.2, and NetBSD 7.0. Not
 * available on Mac OS or Windows including MinGW (where it is only provided by
 * the separate winpthreads library).
 */
#if BUILD2_AUTOCONF_GLIBC_PREREQ(2, 2)     || \
    BUILD2_AUTOCONF_FREEBSD_PREREQ(5, 0)   || \
    BUILD2_AUTOCONF_OPENBSD_PREREQ(201211) || \
    BUILD2_AUTOCONF_NETBSD_PREREQ(7, 0)
#  define HAVE_SEM_TIMEDWAIT 1
#endif
