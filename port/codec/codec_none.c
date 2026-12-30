// No decoder: music and voices stay silent and movies are left out, everything else works.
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

VideoCodec *VideoCodec_Open(void)
{
    return 0;
}

int VideoCodec_Decode(VideoCodec *codec, const uint8_t *data, int size, CodecPicture *picture)
{
    (void)codec;
    (void)data;
    (void)size;
    (void)picture;
    return 0;
}

void VideoCodec_Reset(VideoCodec *codec)
{
    (void)codec;
}

void VideoCodec_Close(VideoCodec *codec)
{
    (void)codec;
}
