struct Node { void* data; Node* next; };
struct Lst { int a; Node* first; };
struct Ob { char pad[0x50]; Lst list; };
extern "C" void DList_Remove(Lst*);
extern "C" void Mem_Free(void*);
extern "C" void func_088F6070(Ob* o){ DList_Remove(&o->list); Mem_Free(o); }
