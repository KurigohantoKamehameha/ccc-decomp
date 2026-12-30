// No decoder: music and voices stay silent, everything else works.
#include "codec.h"

Codec *Codec_Open(CodecKind kind, int channels, int rate, int blockSize, const uint8_t *extra, int extraSize)
{
    (void)kind;
    (void)channels;
    (void)rate;
    (void)blockSize;
    (void)extra;
    (void)extraSize;
    return 0;
}

int Codec_Decode(Codec *codec, const uint8_t *block, int16_t (*out)[2])
{
    (void)codec;
    (void)block;
    (void)out;
    return 0;
}

void Codec_Close(Codec *codec)
{
    (void)codec;
}
