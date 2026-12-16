// HAVE_DINPUT_H

#undef HAVE_DINPUT_H

/* Check for the <dinput.h> header.
 * <dinput.h> declares the DirectInput API.
 *
 * Available on Windows including MinGW. Not available on Linux/glibc or Mac
 * OS.
 */
#if defined(_WIN32)
#  define HAVE_DINPUT_H 1
#endif
