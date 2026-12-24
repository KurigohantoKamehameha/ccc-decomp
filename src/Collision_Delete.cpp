#include "game/funcs.h"
#include "game/protos.h"
#include "game/collision.h"

extern "C" void Collision_Delete(Collision *collision) {
    DList_Remove(&collision->node);
    Mem_Free(collision);
}
