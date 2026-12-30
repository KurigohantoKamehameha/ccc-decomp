// Decoders for the game's compressed sound. A machine without FFmpeg uses codec_none.c, or brings its own file for these calls.
#ifndef PORT_CODEC_H
#define PORT_CODEC_H

#include <stdint.h>

#define CODEC_MAX_SAMPLES 2048
// Decoders may read this far behind a block, so the memory has to be there.
#define CODEC_PADDING 64

typedef enum CodecKind {
    CODEC_ATRAC3,
    CODEC_ATRAC3PLUS
} CodecKind;

typedef struct Codec Codec;

// `extra` is what the header of the file says after the usual format fields. Returns 0 when this cannot be decoded.
Codec *Codec_Open(CodecKind kind, int channels, int rate, int blockSize, const uint8_t *extra, int extraSize);
// Decodes one block into pairs of a left and a right sample. Returns 0 for a broken block.
int Codec_Decode(Codec *codec, const uint8_t *block, int16_t (*out)[2]);
void Codec_Close(Codec *codec);

#endif
