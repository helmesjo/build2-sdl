// HAVE_DXGI_H

#undef HAVE_DXGI_H

/* Check for the <dxgi.h> header.
 * <dxgi.h> declares the DXGI (DirectX Graphics Infrastructure) API.
 *
 * Available on Windows including MinGW. Not available on Linux/glibc or Mac
 * OS.
 */
#if defined(_WIN32)
#  define HAVE_DXGI_H 1
#endif
