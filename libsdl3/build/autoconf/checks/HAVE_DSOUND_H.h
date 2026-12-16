// HAVE_DSOUND_H

#undef HAVE_DSOUND_H

/* Check for the <dsound.h> header.
 * <dsound.h> declares the DirectSound API.
 *
 * Available on Windows including MinGW. Not available on Linux/glibc or Mac
 * OS.
 */
#if defined(_WIN32)
#  define HAVE_DSOUND_H 1
#endif
