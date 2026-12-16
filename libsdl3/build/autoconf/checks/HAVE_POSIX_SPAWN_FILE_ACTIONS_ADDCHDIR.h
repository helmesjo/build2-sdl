// HAVE_POSIX_SPAWN_FILE_ACTIONS_ADDCHDIR : BUILD2_AUTOCONF_LIBC_VERSION

#ifndef BUILD2_AUTOCONF_LIBC_VERSION
#  error BUILD2_AUTOCONF_LIBC_VERSION appears to be conditionally included
#endif

#undef HAVE_POSIX_SPAWN_FILE_ACTIONS_ADDCHDIR

// NOTE: keep consistent with HAVE_POSIX_SPAWN_FILE_ACTIONS_ADDCHDIR_NP.

/* Check for the posix_spawn_file_actions_addchdir() function.
 * posix_spawn_file_actions_addchdir() is the POSIX.1-2024 standardized version
 * of posix_spawn_file_actions_addchdir_np().
 *
 * Available on Linux/glibc 2.44, FreeBSD 16.0, OpenBSD 8.0, NetBSD 10.0, and
 * Mac OS 26.0. Not available on Windows including MinGW.
 */
#if BUILD2_AUTOCONF_GLIBC_PREREQ(2, 44)    || \
    BUILD2_AUTOCONF_FREEBSD_PREREQ(16, 0)  || \
    BUILD2_AUTOCONF_OPENBSD_PREREQ(202610) || \
    BUILD2_AUTOCONF_NETBSD_PREREQ(10, 0)   || \
    BUILD2_AUTOCONF_MACOS_PREREQ(26, 0)
#  define HAVE_POSIX_SPAWN_FILE_ACTIONS_ADDCHDIR 1
#endif
