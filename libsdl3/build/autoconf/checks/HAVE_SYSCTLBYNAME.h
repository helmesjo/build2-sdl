// HAVE_SYSCTLBYNAME : BUILD2_AUTOCONF_LIBC_VERSION

#ifndef BUILD2_AUTOCONF_LIBC_VERSION
#  error BUILD2_AUTOCONF_LIBC_VERSION appears to be conditionally included
#endif

#undef HAVE_SYSCTLBYNAME

/* Check for the sysctlbyname() function.
 * sysctlbyname() retrieves or sets a kernel state value identified by name.
 *
 * Available on FreeBSD (since 2.2.5), NetBSD 2.0, and Mac OS. Not available on
 * Linux/glibc, OpenBSD, or Windows including MinGW.
 */
#if defined(__FreeBSD__)                || \
    BUILD2_AUTOCONF_NETBSD_PREREQ(2, 0) || \
    defined(__APPLE__)
#  define HAVE_SYSCTLBYNAME 1
#endif
