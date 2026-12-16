// HAVE_ELF_AUX_INFO : BUILD2_AUTOCONF_LIBC_VERSION

#ifndef BUILD2_AUTOCONF_LIBC_VERSION
#  error BUILD2_AUTOCONF_LIBC_VERSION appears to be conditionally included
#endif

#undef HAVE_ELF_AUX_INFO

/* Check for the elf_aux_info() function.
 * elf_aux_info() retrieves a value from the ELF auxiliary vector.
 *
 * Available on FreeBSD 12.0 and OpenBSD 7.6. Not available on Linux/glibc (see
 * getauxval() instead), Mac OS, or Windows including MinGW.
 */
#if BUILD2_AUTOCONF_FREEBSD_PREREQ(12, 0) || \
    BUILD2_AUTOCONF_OPENBSD_PREREQ(202410)
#  define HAVE_ELF_AUX_INFO 1
#endif
