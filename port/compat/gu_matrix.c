// Stands in for src/gu/guSetMatrix_internal.c and src/gu/sceGuBoneMatrix.c, which copy matrices with MIPS instructions.

typedef struct GuContext {
    unsigned int *start;
    unsigned int *stall;
    unsigned int *current;
} GuContext;

typedef struct GuState {
    char pad0[0x48];
    GuContext *ctx;
} GuState;

extern GuState D_08AF2C84;

// The graphics chip takes the upper 24 bits of a float.
static unsigned int *PutRow(unsigned int *list, unsigned int command, const float *row, int count)
{
    int i;
    for (i = 0; i < count; i++) {
        unsigned int bits;
        __builtin_memcpy(&bits, &row[i], 4);
        *list++ = command | bits >> 8;
    }
    return list;
}

void guSetMatrix_internal(GuContext *context, int type, const float *matrix)
{
    static const unsigned int starts[4] = {0x3E000000, 0x3C000000, 0x3A000000, 0x40000000};
    static const unsigned int values[4] = {0x3F000000, 0x3D000000, 0x3B000000, 0x41000000};
    unsigned int *list = context->current;
    int row;
    if (type < 0 || type > 3)
        return;
    *list++ = starts[type];
    for (row = 0; row < 4; row++)
        list = PutRow(list, values[type], matrix + row * 4, type == 0 ? 4 : 3);
    context->current = list;
}

void sceGuBoneMatrix(unsigned int index, const float *matrix)
{
    GuContext *context = D_08AF2C84.ctx;
    unsigned int *list = context->current;
    int row;
    *list++ = 0xFF000000;
    *list++ = 0x2A000000 | index * 12;
    for (row = 0; row < 4; row++)
        list = PutRow(list, 0x2B000000, matrix + row * 4, 3);
    context->current = list;
}
