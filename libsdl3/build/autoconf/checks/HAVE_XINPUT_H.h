// HAVE_XINPUT_H

#undef HAVE_XINPUT_H

/* Check for the <xinput.h> header.
 * <xinput.h> declares the XInput game controller API.
 *
 * Available on Windows including MinGW. Not available on Linux/glibc or Mac
 * OS.
 */
#if defined(_WIN32)
#  define HAVE_XINPUT_H 1
#endif
