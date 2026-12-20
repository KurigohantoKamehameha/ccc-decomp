extern "C" char Layout_Init[];
extern "C" int __vec_new(int, int, int, void*);
extern "C" int LayoutSet_Ctor(int p0){ __vec_new(p0, 0x3, 0x60, (&Layout_Init)); return p0; }
