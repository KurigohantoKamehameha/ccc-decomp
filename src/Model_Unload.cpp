#include "game/funcs.h"
struct S1;
struct S1 { char pad0[0x4]; int f4; unsigned char f8; char pad9[0x127]; int f130; int f134; char pad138[0x8]; int f140; };
extern "C" char TexRef_Dtor[];
extern "C" int Model_ReleaseDrawLists();
extern "C" int Model_FreeMemory(S1*, int);
extern "C" int __vec_delete(int, int, int, void*, int, int);
extern "C" int ObjFile_FindValueByKey(int);
extern "C" int Model_DeleteTextures(S1*);
extern "C" void Model_Unload(S1* p0){ Model_ReleaseDrawLists(); if (!(p0->f130 == 0)) { Model_FreeMemory(p0, p0->f130); p0->f130 = 0; } if (!(p0->f134 == 0)) { Model_FreeMemory(p0, p0->f134); p0->f134 = 0; } if (!(p0->f140 == 0)) { __vec_delete(p0->f140, -1, 0x18, (&TexRef_Dtor), 0x1, 0); p0->f140 = 0; } if (!(p0->f8 != 0)) { if (!(p0->f4 == 0)) { ObjFile_FindValueByKey(p0->f4); Model_DeleteTextures(p0); File_Free(p0->f4); p0->f4 = 0; } } return; }
