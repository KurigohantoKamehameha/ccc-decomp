#include "game/funcs.h"
#include "game/protos.h"
struct Node { void* data; Node* next; };
struct Lst { int a; Node* first; };
struct Ob { char pad[0x50]; Lst list; };
extern "C" void func_088F5EFC(Ob* o){ DList_Init(&o->list); }
