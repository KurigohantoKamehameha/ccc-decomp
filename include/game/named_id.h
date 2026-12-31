#ifndef GAME_NAMED_ID_H
#define GAME_NAMED_ID_H

#include "game/ref.h"
#include "game/vec.h"

typedef struct NamedId {
    REF(const char) name;
    int id;
} NamedId;

#endif
