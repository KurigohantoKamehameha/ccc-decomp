struct S1;
struct S1 { char pad0[0xCD]; unsigned char fCD; char padCE[0x2]; int fD0; };
extern "C" char D_089BD5E0[1];
extern "C" int Layout_Release(void*);
extern "C" int func_089564D0(int);
extern "C" int func_0895668C(int);
extern "C" int File_Free(int);
extern "C" int TexBank_Free(int);
extern "C" int ResTable_Remove(int);
extern "C" int LayoutRes_Unload(int);
extern "C" int func_089A4BF8(void*, void*, int);
extern "C" int func_088D56B8(S1* p0){ Layout_Release(((char*)p0 + 80)); if (!(p0->fCD == 0)) { func_089564D0(p0->fCD); } if (!(p0->fD0 == 0)) { func_0895668C(p0->fD0); File_Free(p0->fD0); p0->fD0 = 0; } TexBank_Free(0x18F); ResTable_Remove(0x41A); LayoutRes_Unload(0x410); int r7 = func_089A4BF8(((char*)p0 + 176), (&D_089BD5E0), 0); return r7; }
