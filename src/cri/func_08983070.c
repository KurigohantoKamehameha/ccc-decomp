#include "game/unsized.h"
struct Decoder { char pad00[0x24]; int limit; short f28, count; char pad2C[0x10]; int f3C, left, right; };
extern int D_08AF2550;
extern int D_08AF2558[UNSIZED];
extern void func_08982978(struct Decoder *, void *, int);

static inline int absolute(int value)
{
    return value < -value ? -value : value;
}

int func_08983070(struct Decoder *decoder, int index, int *right)
{
    int left;
    func_08982978(decoder, &decoder->f3C, index);
    *right = decoder->right;
    left = decoder->left;
    if (*right != 0 && *right == -decoder->limit)
        return -2;
    if (decoder->count == 0)
        return -1;
    if (left < 0 && decoder->limit == -left) {
        if (*right >= 0)
            return -1;
        if (D_08AF2550 == 0)
            return -2;
    }
    if (*right >= 0)
        return absolute(left);
    if (D_08AF2550 != 0 && D_08AF2558[D_08AF2550 - 1] == *right) {
        D_08AF2550--;
        return absolute(left);
    }
    D_08AF2558[D_08AF2550++] = *right;
    return -*right;
}
