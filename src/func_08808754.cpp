extern "C" char Palette16x32_Ctor[];
extern "C" int __vec_new(int, int, int, void*);
extern "C" int func_08808754(int p0){ __vec_new(p0, 0x3, 0x40, (&Palette16x32_Ctor)); return p0; }
