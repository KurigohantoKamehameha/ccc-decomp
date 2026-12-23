#include "game/funcs.h"
#include "game/protos.h"
struct Node { void* data; Node* next; };
struct Lst { int a; Node* first; };
struct Ob { char pad[0x50]; Lst list; };
extern "C" void Collision_Delete(Ob* o){ DList_Remove(&o->list); Mem_Free(o); }
