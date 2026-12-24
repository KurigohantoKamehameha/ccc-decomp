struct K { float frameCount; float frameTime; };
struct C { char pad[0x18]; void* vt; K* data; };
extern "C" void FileBuffer_Ctor(C*);
extern "C" C* UvAnimData_Ctor(C* c){ FileBuffer_Ctor(c); c->data = 0; return c; }
