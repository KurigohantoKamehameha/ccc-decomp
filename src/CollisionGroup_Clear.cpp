#include "game/collision.h"
#include "game/collision_group.h"

extern "C" void Collision_Delete(Collision *);

extern "C" void CollisionGroup_Clear(CollisionGroup *group)
{
    DListNode *n = group->list.next;
    while (n != &group->list) {
        Collision *collision = (Collision *)n->data;
        n = n->next;
        Collision_Delete(collision);
    }
}
