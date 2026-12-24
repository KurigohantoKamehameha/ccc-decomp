#include "game/funcs.h"
#include "game/protos.h"
#include "game/collision_group.h"
struct Node { void* data; Node* next; };
struct Lst { int a; Node* first; };

extern "C" void CollisionGroup_Init(CollisionGroup* o){ DList_Init(((Lst *)&o->data)); }
