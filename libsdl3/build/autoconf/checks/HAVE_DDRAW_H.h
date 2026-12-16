// HAVE_DDRAW_H

#undef HAVE_DDRAW_H

/* Check for the <ddraw.h> header.
 * <ddraw.h> declares the DirectDraw API.
 *
 * Available on Windows including MinGW. Not available on Linux/glibc or Mac
 * OS.
 */
#if defined(_WIN32)
#  define HAVE_DDRAW_H 1
#endif
