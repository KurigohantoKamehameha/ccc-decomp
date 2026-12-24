#include "game/collision.h"
#include "game/collision_group.h"
#include "game/collision_funcs.h"
#include "game/collision_group_funcs.h"

void CollisionGroup_Clear(CollisionGroup *group)
{
    DListNode *n = group->list.next;
    while (n != &group->list) {
        Collision *collision = (Collision *)n->data;
        n = n->next;
        Collision_Delete(collision);
    }
}
