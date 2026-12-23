struct K { float f0; float f4; };
struct C { char pad[0x18]; void* vt; K* f1C; };
extern "C" K* File_Load(void*, int, int, int, int, int);
extern "C" void UvAnimData_Relocate(C*);
extern "C" void UvAnimData_LoadFileMode4(C* c, void* src){ c->f1C = File_Load(src, 4, 0, -1, 0, 0); UvAnimData_Relocate(c); }
