#include "game/ref.h"

struct Tone { int f0; char pad04[8]; int fC; char pad10[0x50]; };
struct Chunk { char pad00[0x10]; unsigned first, last; char pad18[8]; struct Tone tones[1]; };
extern int func_0899C3B8(void *, struct Chunk **);

int _sceSsSdphd_getToneParam(void *header, unsigned index, struct Tone **out)
{
    struct Chunk *chunk;
    struct Tone *tone;
    if (func_0899C3B8(header, &chunk) < 0)
        return -1;
    if (index < chunk->first || index > chunk->last)
        return -1;
    tone = &chunk->tones[index - chunk->first];
    *out = tone;
    if (tone->f0 != -1 || tone->fC != -1)
        return 0;
    return -1;
}
