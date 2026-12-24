#include "game/collision.h"
#include "game/collision_funcs.h"
#include "game/d_list_funcs.h"
#include "game/mem_funcs.h"

void Collision_Delete(Collision *collision)
{
    DList_Remove(&collision->node);
    Mem_Free(collision);
}
