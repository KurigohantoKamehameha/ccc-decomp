struct Node { void* data; Node* next; };
struct Lst { int a; Node* first; };
struct Ob { char pad[0x50]; Lst list; };
extern "C" void Collision_Delete(void*);
extern "C" void CollisionGroup_Clear(Ob* o){ Node* n = o->list.first; while (n != (Node*)&o->list) { void* d = n->data; n = n->next; Collision_Delete(d); } }
