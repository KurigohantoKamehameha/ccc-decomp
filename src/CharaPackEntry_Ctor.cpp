#include "game/chara_pack_entry.h"

extern "C" void *memset(void *, int, unsigned int);
extern "C" CharaPackInfo *CharaPackEntry_Ctor(CharaPackInfo *s)
{
    int invalid = -1;
    s->data = 0;
    s->obj = 0;
    s->role = invalid;
    s->position.x = 0;
    s->position.y = 0;
    s->position.z = 0;
    s->state = 0;
    s->side = invalid;
    s->id = invalid;
    s->secondaryId = invalid;
    s->linkId = invalid;
    s->f84 = invalid;
    s->costume = invalid;
    s->variant = 1;
    s->f90 = invalid;
    s->spawn = invalid;
    s->f98 = invalid;
    s->battleEnemyId = invalid;
    s->fA0 = invalid;
    s->fA4 = 0;
    s->player = 0;
    s->quiet = 0;
    s->force = 0;
    s->ready = 0;
    s->positionDirty = 0;
    s->rotationDirty = 0;
    s->immediate = 0;
    s->fAF = 0;
    s->altData = 0;
    s->async = 0;
    memset(s->name, 0, 32);
    memset(s->alias, 0, 32);
    return s;
}
