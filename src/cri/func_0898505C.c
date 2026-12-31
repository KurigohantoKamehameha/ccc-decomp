#include "game/addr.h"
struct Block { char bytes[0x100]; };
struct Coder { int f00; char head[0x100]; };
extern void *memcpy(void *, const void *, UAddr);
extern int func_089870C4(int, char *, int, char *, int);

long long func_0898505C(struct Coder *coder, char *source, long long size, char *output, long long capacity)
{
    int result;
    memcpy(coder->head, source + size - 0x100, 0x100);
    result = func_089870C4(0, source, size - 0x100, output + 0x100, capacity - 0x100);
    if (result <= 0)
        return 0;
    memcpy(output, coder->head, 0x100);
    result += 0x100;
    return result;
}
