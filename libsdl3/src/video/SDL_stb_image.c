/* SDL's additions to stb_image, on top of the stb_image package.
 *
 * Upstream SDL compiles a modified copy of stb_image v2.30
 * (src/video/stb_image.h) into SDL_stb.c. This package uses the stb_image
 * package instead and compiles its implementation here, configured the way
 * SDL_stb.c configures it (PNG and JPEG only, SDL's allocator and assert).
 * SDL_stb.c calls the functions below instead of stb_image directly (see
 * SDL_stb.c.patch). They provide what SDL's modifications add:
 *
 * - Errors are reported through SDL_SetError().
 *
 * - SDL_stbi_load_from_callbacks() rewinds the stream past any bytes
 *   stb_image read ahead, so the stream ends up right after the image as
 *   with SDL's copy.
 *
 * - SDL_stbi_load_png_with_palette() returns the 8-bit palette indices and
 *   the RGBA palette of an indexed PNG instead of expanded pixels. SDL's
 *   copy threads a palette buffer through stb_image's PNG decoder. Here
 *   the PLTE and tRNS chunks are read from the stream, the image is
 *   decoded to RGBA, and each pixel is mapped back to its palette index.
 *   For a palette with duplicate entries the first matching index is used.
 *
 * - SDL_stbi_jpeg_to_nv12() decodes a JPEG to NV12 directly from the
 *   decoded YCbCr planes, as output_jpeg_nv12() in SDL's copy does.
 *
 * When updating to a new SDL version, compare upstream's SDL_stb.c and the
 * SDL changes in its stb_image.h with this file.
 */
#include "SDL_internal.h"

#ifndef SDL_DISABLE_STB

#define STBI_MALLOC(sz)        SDL_malloc(sz)
#define STBI_REALLOC(p, newsz) SDL_realloc(p, newsz)
#define STBI_FREE(p)           SDL_free(p)
#define STBI_ASSERT(x)         SDL_assert(x)

#define STB_IMAGE_STATIC
#define STBI_FAILURE_USERMSG
#if defined(__ARM_NEON)
#define STBI_NEON
#endif
#define STBI_ONLY_PNG
#define STBI_ONLY_JPEG
#define STBI_NO_HDR
#define STBI_NO_LINEAR
#define STBI_NO_STDIO
#define STB_IMAGE_IMPLEMENTATION

// Only some of stb_image's functions are used.
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#endif
#include "SDL_stb_image.h"
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic pop
#endif

static stbi_uc *SDL_stbi_error(void)
{
    SDL_SetError("%s", stbi_failure_reason());
    return NULL;
}

stbi_uc *SDL_stbi_load_from_memory(const stbi_uc *buffer, int len, int *x, int *y, int *comp, int req_comp)
{
    stbi_uc *pixels = stbi_load_from_memory(buffer, len, x, y, comp, req_comp);
    return pixels ? pixels : SDL_stbi_error();
}

stbi_uc *SDL_stbi_load_from_callbacks(const stbi_io_callbacks *clbk, void *user, int *x, int *y, int *comp, int req_comp)
{
    stbi__context s;
    stbi_uc *pixels;

    stbi__start_callbacks(&s, (stbi_io_callbacks *)clbk, user);
    pixels = stbi__load_and_postprocess_8bit(&s, x, y, comp, req_comp);
    if (!pixels) {
        return SDL_stbi_error();
    }

    // Give back the bytes stb_image read past the end of the image.
    if (s.read_from_callbacks && s.img_buffer_end > s.img_buffer) {
        clbk->skip(user, (int)(s.img_buffer - s.img_buffer_end));
    }
    return pixels;
}

static bool SDL_stbi_read_png_palette(SDL_IOStream *src, Uint8 *palette, int *ncolors)
{
    static const Uint8 signature[8] = { 0x89, 'P', 'N', 'G', '\r', '\n', 0x1A, '\n' };
    Uint8 header[8];

    *ncolors = 0;
    if (SDL_ReadIO(src, header, sizeof(header)) != sizeof(header) ||
        SDL_memcmp(header, signature, sizeof(signature)) != 0) {
        return SDL_SetError("Not a PNG file");
    }

    for (;;) {
        Uint32 length, type, i;

        if (!SDL_ReadU32BE(src, &length) || !SDL_ReadU32BE(src, &type)) {
            return SDL_SetError("Corrupt PNG");
        }
        if (type == STBI__PNG_TYPE('I', 'D', 'A', 'T') ||
            type == STBI__PNG_TYPE('I', 'E', 'N', 'D')) {
            break;
        }

        if (type == STBI__PNG_TYPE('P', 'L', 'T', 'E')) {
            if (length == 0 || length > 256 * 3 || length % 3 != 0) {
                return SDL_SetError("Corrupt PNG: invalid PLTE");
            }
            for (i = 0; i < length / 3; ++i) {
                Uint8 *entry = palette + i * 4;
                if (SDL_ReadIO(src, entry, 3) != 3) {
                    return SDL_SetError("Corrupt PNG");
                }
                entry[3] = 255;
            }
            *ncolors = (int)(length / 3);
        } else if (type == STBI__PNG_TYPE('t', 'R', 'N', 'S')) {
            if (*ncolors == 0 || length > (Uint32)*ncolors) {
                return SDL_SetError("Corrupt PNG: invalid tRNS");
            }
            for (i = 0; i < length; ++i) {
                if (!SDL_ReadU8(src, &palette[i * 4 + 3])) {
                    return SDL_SetError("Corrupt PNG");
                }
            }
        } else if (SDL_SeekIO(src, length, SDL_IO_SEEK_CUR) < 0) {
            return false;
        }

        // Skip the chunk's CRC.
        if (SDL_SeekIO(src, 4, SDL_IO_SEEK_CUR) < 0) {
            return false;
        }
    }

    if (*ncolors == 0) {
        return SDL_SetError("Corrupt PNG: missing PLTE");
    }
    return true;
}

stbi_uc *SDL_stbi_load_png_with_palette(SDL_IOStream *src, const stbi_io_callbacks *clbk, int *x, int *y, unsigned int *palette_buffer, int palette_buffer_len)
{
    Uint8 *palette = (Uint8 *)palette_buffer;
    Uint32 keys[512];
    Sint16 values[512];
    const Uint32 mask = SDL_arraysize(keys) - 1;
    Sint64 start;
    int ncolors, comp, i, npixels;
    stbi_uc *rgba, *indices;

    if (palette_buffer_len < 256) {
        SDL_SetError("Palette buffer too small");
        return NULL;
    }

    start = SDL_TellIO(src);
    if (!SDL_stbi_read_png_palette(src, palette, &ncolors)) {
        return NULL;
    }
    if (SDL_SeekIO(src, start, SDL_IO_SEEK_SET) < 0) {
        return NULL;
    }

    rgba = SDL_stbi_load_from_callbacks(clbk, src, x, y, &comp, STBI_rgb_alpha);
    if (!rgba) {
        return NULL;
    }

    // Map each RGBA color to the first palette index that has it.
    for (i = 0; i < (int)SDL_arraysize(values); ++i) {
        values[i] = -1;
    }
    for (i = 0; i < ncolors; ++i) {
        Uint32 key, h;
        SDL_memcpy(&key, palette + i * 4, 4);
        for (h = (key * 2654435761u) >> 23; values[h] != -1; h = (h + 1) & mask) {
            if (keys[h] == key) {
                break;
            }
        }
        if (values[h] == -1) {
            keys[h] = key;
            values[h] = (Sint16)i;
        }
    }

    npixels = *x * *y;
    indices = (stbi_uc *)SDL_malloc(npixels);
    if (!indices) {
        SDL_free(rgba);
        return NULL;
    }
    for (i = 0; i < npixels; ++i) {
        Uint32 key, h;
        SDL_memcpy(&key, rgba + i * 4, 4);
        for (h = (key * 2654435761u) >> 23; values[h] != -1 && keys[h] != key; h = (h + 1) & mask) {
        }
        if (values[h] == -1) {
            SDL_free(indices);
            SDL_free(rgba);
            SDL_SetError("Corrupt PNG: color not in palette");
            return NULL;
        }
        indices[i] = (stbi_uc)values[h];
    }

    SDL_free(rgba);
    return indices;
}

bool SDL_stbi_jpeg_to_nv12(const void *src, int len, int width, int height, void *dst, int dst_pitch)
{
    stbi__context s;
    stbi__jpeg *z;
    Uint8 *y_plane = (Uint8 *)dst;
    Uint8 *uv_plane = y_plane + (height * dst_pitch);
    unsigned int i, j;
    bool result = false;

    stbi__start_mem(&s, (const stbi_uc *)src, len);

    z = (stbi__jpeg *)SDL_calloc(1, sizeof(*z));
    if (!z) {
        return false;
    }
    z->s = &s;
    stbi__setup_jpeg(z);
    s.img_n = 0; // make stbi__cleanup_jpeg safe

    // Leave the image in YCbCr format.
    if (!stbi__decode_jpeg_image(z)) {
        SDL_stbi_error();
        goto done;
    }

    if ((int)s.img_x != width || (int)s.img_y != height) {
        SDL_SetError("Unexpected size");
        goto done;
    }
    if (s.img_n == 3 && (z->rgb == 3 || (z->app14_color_transform == 0 && !z->jfif))) {
        SDL_SetError("Can't convert RGB to NV12");
        goto done;
    }

    // Copy the Y plane.
    if (dst_pitch == (int)s.img_x) {
        SDL_memcpy(y_plane, z->img_comp[0].data, s.img_y * s.img_x);
    } else {
        for (i = 0; i < s.img_y; ++i) {
            SDL_memcpy(y_plane + i * dst_pitch, z->img_comp[0].data + i * s.img_x, s.img_x);
        }
    }

    if (s.img_n == 3) {
        // NV12: U and V are interleaved, each subsampled by 2.
        const int nv12_hs = 2;
        const int nv12_vs = 2;
        const int u_hs = (z->img_h_max / z->img_comp[1].h);
        const int u_vs = (z->img_v_max / z->img_comp[1].v);
        const int v_hs = (z->img_h_max / z->img_comp[2].h);
        const int v_vs = (z->img_v_max / z->img_comp[2].v);
        for (i = 0; i < (s.img_y + 1) / 2; ++i) {
            stbi_uc *src_u = z->img_comp[1].data + i * (1 + (nv12_vs - u_vs)) * z->img_comp[1].x;
            stbi_uc *src_v = z->img_comp[2].data + i * (1 + (nv12_vs - v_vs)) * z->img_comp[2].x;
            stbi_uc *out = uv_plane + i * dst_pitch;
            for (j = 0; j < (s.img_x + 1) / 2; ++j) {
                *out++ = *src_u;
                src_u += 1 + (nv12_hs - u_hs);
                *out++ = *src_v;
                src_v += 1 + (nv12_hs - v_hs);
            }
        }
    } else {
        // Grayscale.
        for (i = 0; i < (s.img_y + 1) / 2; ++i) {
            SDL_memset(uv_plane + i * dst_pitch, 0x80, ((s.img_x + 1) / 2) * 2);
        }
    }
    result = true;

done:
    stbi__cleanup_jpeg(z);
    SDL_free(z);
    return result;
}

void SDL_stbi_image_free(void *pixels)
{
    stbi_image_free(pixels);
}

#endif // SDL_DISABLE_STB
