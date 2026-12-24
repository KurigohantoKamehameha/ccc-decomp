#include "game/osioki.h"

extern "C" {
typedef struct M
{
    char p[0x90];
    short flags;
} M;

extern void Osioki_DeleteEffect(Osioki *);
extern M *EffectSystem_Create(int, int);

void Osioki_CreateEffect(Osioki *osioki, int kind, int arg2)
{
    int id = -1;
    M *m;
    switch (kind) {
    case 0:
        id = 0x2032172;
        break;
    case 1:
        id = 0x20322B2;
        break;
    case 2:
        id = 0x2032173;
        break;
    case 3:
        id = 0x20322B3;
        break;
    case 4:
        id = 0x2032177;
        break;
    case 5:
        break;
    }
    if (id != -1) {
        Osioki_DeleteEffect(osioki);
        m = EffectSystem_Create(id, 1);
        if (m) {
            m->flags |= 0x4000;
            if (id == 4)
                osioki->effect = m;
        }
    }
}
}
