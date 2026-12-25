#include "game/battle_effect_funcs.h"
#include "game/battle_effect_paths_funcs.h"
#include "game/field_map_funcs.h"
#include "game/mem_funcs.h"

inline void *operator new(unsigned int size)
{
    return Mem_New(size);
}

struct Item;

struct Item {
    char data[0x80];

    Item() { FieldMap_Ctor((FieldMap *)this); }
};

struct Triple {
    int x, y, z;
};

struct Config {
    int id, kind;
    int a[4], b[4], c[4], d[4], e[4], f[4];
    int mode, flags;
    Triple position;
    int slots[4];
};

struct Owner {
    Config config;
    char state[0x300];
    int current;
    Item *items[3];
    int count, step;
    int indices[2];
    unsigned char active, ready;
};

Owner *BattleEffect_Ctor(Owner *owner, Config *config)
{
    owner->config.id = config->id;
    owner->config.kind = config->kind;
    for (int i = 0; i < 4; ++i)
        owner->config.a[i] = config->a[i];
    for (int i = 0; i < 4; ++i)
        owner->config.b[i] = config->b[i];
    for (int i = 0; i < 4; ++i)
        owner->config.c[i] = config->c[i];
    for (int i = 0; i < 4; ++i)
        owner->config.d[i] = config->d[i];
    for (int i = 0; i < 4; ++i)
        owner->config.e[i] = config->e[i];
    for (int i = 0; i < 4; ++i)
        owner->config.f[i] = config->f[i];
    owner->config.mode = config->mode;
    owner->config.flags = config->flags;
    owner->config.position = config->position;
    for (int i = 0; i < 4; ++i)
        owner->config.slots[i] = config->slots[i];
    BattleEffectPaths_Ctor((BattleEffectPaths *)owner->state);
    owner->current = -1;
    owner->count = 0;
    owner->step = 0;
    owner->active = 0;
    owner->ready = 0;
    for (int i = 0; i < 3; ++i)
        owner->items[i] = 0;
    for (unsigned i = 0; i < 2; ++i)
        owner->indices[i] = -1;
    for (int i = 0; i < 3; ++i)
        owner->items[i] = new Item;
    return owner;
}
