struct S1;
struct S1 { int flags; int shape; int fieldObj; int owner; S1* node; };
extern "C" S1* Mem_New(int);
extern "C" int DList_Init(void*);
extern "C" void* AreaShape_New(int p0){ S1* r0 = Mem_New(0x1C); DList_Init(((char*)r0 + 16)); r0->node = r0; r0->flags = 0; r0->shape = p0; r0->fieldObj = 0; r0->owner = 0; return r0; }
