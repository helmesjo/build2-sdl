// HAVE_LINUX_INPUT_H

#undef HAVE_LINUX_INPUT_H

/* Check for the <linux/input.h> header.
 * <linux/input.h> is the Linux kernel UAPI header that describes the evdev
 * input event interface.
 *
 * Available on Linux including Linux/glibc. Not available on Mac OS or Windows
 * including MinGW. Note that on FreeBSD it is provided by the separate
 * evdev-proto package and is not detected.
 */
#if defined(__linux__)
#  define HAVE_LINUX_INPUT_H 1
#endif
