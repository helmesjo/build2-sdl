// HAVE_ITOA

#undef HAVE_ITOA

/* Check for the itoa() function.
 * itoa() is the deprecated POSIX-style name of the Microsoft-specific _itoa()
 * function that converts an integer to a string.
 *
 * Available on Windows including MinGW. Not available on Linux/glibc or Mac
 * OS.
 */
#if defined(_WIN32)
#  define HAVE_ITOA 1
#endif
