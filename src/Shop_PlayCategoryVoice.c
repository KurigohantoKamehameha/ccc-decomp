#include "game/funcs.h"
extern void *g_Sound;
typedef struct O { char pad[0xDC4]; int fDC4; } O;
void Shop_PlayCategoryVoice(O *o)
{
    int id = -1;
    switch (o->fDC4) {
    case 1: id = 0x2A63; break;
    case 2: id = 0x2A64; break;
    case 3: id = 0x2A65; break;
    case 4: id = 0x2A66; break;
    case 5: id = 0x2A67; break;
    case 6: id = 0x2A68; break;
    case 7:
        if (!Flag_Get(0x58B)) id = 0x2A6A; else id = 0x2A69;
        break;
    }
    if (id >= 0)
        { int z = 0; Sound_PlayVoice(g_Sound, (char *)id, 1, z, 0, 0x7F); }
}
