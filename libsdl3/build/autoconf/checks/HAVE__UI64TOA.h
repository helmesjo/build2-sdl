// HAVE__UI64TOA

#undef HAVE__UI64TOA

/* Check for the _ui64toa() function.
 * _ui64toa() is a Microsoft-specific function that converts an unsigned 64-bit
 * integer to a string.
 *
 * Available on Windows including MinGW. Not available on Linux/glibc or Mac
 * OS.
 */
#if defined(_WIN32)
#  define HAVE__UI64TOA 1
#endif
