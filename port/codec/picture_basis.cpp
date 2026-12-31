// Pictures through Basis Universal, built by tools/build_basis.sh.
#include "picture.h"

#include <basisu_transcoder.h>

#include <string.h>

#define HEADER_SIZE 80
#define MAX_SIZE 8192

static uint32_t Read32(const uint8_t *p)
{
    return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24;
}

extern "C" int Picture_Start(void)
{
    basist::basisu_transcoder_init(false);
    return 1;
}

extern "C" int Picture_ReadSize(const uint8_t *file, int size, int *width, int *height)
{
    if (size < HEADER_SIZE || memcmp(file, "\xABKTX 20\xBB\r\n\x1A\n", 12))
        return 0;
    *width = (int)Read32(file + 20);
    *height = (int)Read32(file + 24);
    return *width > 0 && *width <= MAX_SIZE && *height > 0 && *height <= MAX_SIZE;
}

extern "C" int Picture_Decode(const uint8_t *file, int size, uint32_t *pixels, int count)
{
    basist::ktx2_transcoder reader;
    return reader.init(file, size) && reader.start_transcoding() && reader.get_width() * reader.get_height() == (uint32_t)count
        && reader.transcode_image_level(0, 0, 0, pixels, count, basist::transcoder_texture_format::cTFRGBA32);
}
