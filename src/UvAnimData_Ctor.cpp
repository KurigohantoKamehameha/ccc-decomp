struct K { float f0; float f4; };
struct C { char pad[0x18]; void* vt; K* f1C; };
extern "C" void FileBuffer_Ctor(C*);
extern "C" C* UvAnimData_Ctor(C* c){ FileBuffer_Ctor(c); c->f1C = 0; return c; }
