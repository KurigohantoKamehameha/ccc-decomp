struct F { int prev; int next; int flags; int refs; int data; int size; char name[0x40]; int packRefs; int packData; int packCount; int heap; int newFn; int freeFn; };
extern "C" void ListLink_Ctor(F*);
extern "C" F* ObjFileEntry_Ctor(F* f){ ListLink_Ctor(f); f->packData = 0; f->flags = 0; f->refs = 0; f->data = 0; f->packRefs = 0; f->newFn = 0; f->freeFn = 0; return f; }
