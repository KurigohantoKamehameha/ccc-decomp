// Decoding through FFmpeg's libavcodec, built with nothing but the decoders used here (tools/build_ffmpeg.sh).
#include "codec.h"

#include <libavcodec/avcodec.h>
#include <string.h>

struct Codec {
    AVCodecContext *context;
    AVPacket *packet;
    AVFrame *frame;
    int blockSize;
};

Codec *Codec_Open(CodecKind kind, int channels, int rate, int blockSize, const uint8_t *extra, int extraSize)
{
    const AVCodec *decoder = avcodec_find_decoder(kind == CODEC_ATRAC3 ? AV_CODEC_ID_ATRAC3 : AV_CODEC_ID_ATRAC3P);
    Codec *codec = av_mallocz(sizeof(*codec));
    codec->context = avcodec_alloc_context3(decoder);
    codec->packet = av_packet_alloc();
    codec->frame = av_frame_alloc();
    codec->blockSize = blockSize;
    codec->context->sample_rate = rate;
    codec->context->block_align = blockSize;
    av_channel_layout_default(&codec->context->ch_layout, channels);
    codec->context->extradata = av_mallocz(extraSize + AV_INPUT_BUFFER_PADDING_SIZE);
    codec->context->extradata_size = extraSize;
    memcpy(codec->context->extradata, extra, extraSize);
    if (!decoder || avcodec_open2(codec->context, decoder, 0) < 0) {
        Codec_Close(codec);
        return 0;
    }
    return codec;
}

static int16_t ToSample(float value)
{
    value *= 32768;
    return value < -32768 ? -32768 : value > 32767 ? 32767 : (int16_t)value;
}

int Codec_Decode(Codec *codec, const uint8_t *block, int16_t (*out)[2])
{
    AVFrame *frame = codec->frame;
    const float *left;
    const float *right;
    int count, i;
    codec->packet->data = (uint8_t *)block;
    codec->packet->size = codec->blockSize;
    if (avcodec_send_packet(codec->context, codec->packet) < 0 || avcodec_receive_frame(codec->context, frame) < 0)
        return 0;
    count = frame->nb_samples < CODEC_MAX_SAMPLES ? frame->nb_samples : CODEC_MAX_SAMPLES;
    left = (const float *)frame->extended_data[0];
    right = (const float *)frame->extended_data[frame->ch_layout.nb_channels > 1];
    for (i = 0; i < count; i++) {
        out[i][0] = ToSample(left[i]);
        out[i][1] = ToSample(right[i]);
    }
    return count;
}

void Codec_Close(Codec *codec)
{
    if (!codec)
        return;
    codec->packet->data = 0;
    av_packet_free(&codec->packet);
    av_frame_free(&codec->frame);
    avcodec_free_context(&codec->context);
    av_free(codec);
}

struct VideoCodec {
    AVCodecContext *context;
    AVPacket *packet;
    AVFrame *frame;
};

VideoCodec *VideoCodec_Open(void)
{
    const AVCodec *decoder = avcodec_find_decoder(AV_CODEC_ID_H264);
    VideoCodec *codec = av_mallocz(sizeof(*codec));
    codec->context = avcodec_alloc_context3(decoder);
    codec->packet = av_packet_alloc();
    codec->frame = av_frame_alloc();
    if (!decoder || avcodec_open2(codec->context, decoder, 0) < 0) {
        VideoCodec_Close(codec);
        return 0;
    }
    return codec;
}

int VideoCodec_Decode(VideoCodec *codec, const uint8_t *data, int size, CodecPicture *picture)
{
    AVFrame *frame = codec->frame;
    int i;
    codec->packet->data = (uint8_t *)data;
    codec->packet->size = size;
    avcodec_send_packet(codec->context, size ? codec->packet : 0);
    if (avcodec_receive_frame(codec->context, frame) < 0)
        return 0;
    // The movies of the English patch use the full range of brightness, which has a format of its own.
    if (frame->format != AV_PIX_FMT_YUV420P && frame->format != AV_PIX_FMT_YUVJ420P)
        return 0;
    for (i = 0; i < 3; i++) {
        picture->planes[i] = frame->data[i];
        picture->strides[i] = frame->linesize[i];
    }
    picture->width = frame->width;
    picture->height = frame->height;
    picture->isFullRange = frame->format == AV_PIX_FMT_YUVJ420P;
    return 1;
}

void VideoCodec_Reset(VideoCodec *codec)
{
    avcodec_flush_buffers(codec->context);
}

void VideoCodec_Close(VideoCodec *codec)
{
    if (!codec)
        return;
    codec->packet->data = 0;
    av_packet_free(&codec->packet);
    av_frame_free(&codec->frame);
    avcodec_free_context(&codec->context);
    av_free(codec);
}
