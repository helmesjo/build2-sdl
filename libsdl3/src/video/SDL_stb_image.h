#ifndef SDL_stb_image_h_
#define SDL_stb_image_h_

#include <stb_image.h>

/* SDL's stb_image entry points on top of the stb_image package. See
 * SDL_stb_image.c.
 */
stbi_uc *SDL_stbi_load_from_memory(const stbi_uc *buffer, int len, int *x, int *y, int *comp, int req_comp);
stbi_uc *SDL_stbi_load_from_callbacks(const stbi_io_callbacks *clbk, void *user, int *x, int *y, int *comp, int req_comp);
stbi_uc *SDL_stbi_load_png_with_palette(SDL_IOStream *src, const stbi_io_callbacks *clbk, int *x, int *y, unsigned int *palette_buffer, int palette_buffer_len);
bool SDL_stbi_jpeg_to_nv12(const void *src, int len, int width, int height, void *dst, int dst_pitch);
void SDL_stbi_image_free(void *pixels);

#endif
