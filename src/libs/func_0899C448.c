#include "game/ref.h"

typedef struct {
    unsigned char id[4];
    int unk4;
    int unk8;
    int unkC;
    int programOffset;
    int toneOffset;
    int vagOffset;
} PphdHeader;

static inline unsigned int ReadId(const unsigned char *p)
{
    unsigned int v = p[3];
    v = __builtin_allegrex_ins(v, p[2], 8, 8);
    v = __builtin_allegrex_ins(v, p[1], 16, 8);
    v = __builtin_allegrex_ins(v, p[0], 24, 8);
    return v;
}

static inline int CheckId(const unsigned char *p, unsigned int id)
{
    if (ReadId(p) == id)
        return 0;
    return -1;
}

int func_0899C448(unsigned char *data, unsigned char **out)
{
    unsigned char *p;
    int offset;
    if (data == 0 || ReadId(data) != 0x50504844 || out == 0)
        return -1;
    offset = ((PphdHeader *)data)->programOffset;
    p = data + offset;
    if (offset == -1)
        return -1;
    *out = p;
    return CheckId(p, 0x50505047);
}
