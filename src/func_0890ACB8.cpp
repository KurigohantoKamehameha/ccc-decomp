struct K { float f0; float f4; };
struct C { char pad[0x18]; void* vt; K* f1C; };
extern "C" void File_Free(void*);
extern "C" void func_0890ACB8(C* c){ if (c->f1C) { File_Free(c->f1C); c->f1C = 0; } }
