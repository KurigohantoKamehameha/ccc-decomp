#include "game/ref.h"

typedef struct {
    char unk0[0xA];
    unsigned short division;
    REF(unsigned char) data;
    int unk10;
    int unk14;
    unsigned int trackSize;
    REF(unsigned char) cursor;
} MidiFile;

static inline unsigned int ReadId(const unsigned char *p)
{
    unsigned int v = p[3];
    v = __builtin_allegrex_ins(v, p[2], 8, 8);
    v = __builtin_allegrex_ins(v, p[1], 16, 8);
    v = __builtin_allegrex_ins(v, p[0], 24, 8);
    return v;
}

static inline unsigned short ReadBe16(const unsigned char *p)
{
    return (p[0] << 8) + p[1];
}

static inline unsigned int ReadBe32(const unsigned char *p)
{
    return (p[0] << 24) + (p[1] << 16) + (p[2] << 8) + p[3];
}

int func_0899CB28(unsigned char *data, MidiFile *file)
{
    unsigned short division;
    unsigned int size;
    unsigned char *track;
    unsigned char *p;
    if (ReadId(data) != 0x4D546864)
        return 0x80450005;
    if (ReadBe16(data + 8))
        return 0x80450005;
    division = ReadBe16(data + 12);
    if (division == 0)
        return 0x80450005;
    track = data + 14;
    if (ReadId(track) != 0x4D54726B)
        return 0x80450005;
    p = track + 4;
    size = ReadBe32(p);
    file->division = division;
    file->trackSize = size;
    file->data = data;
    file->cursor = p + 4;
    return 0;
}
