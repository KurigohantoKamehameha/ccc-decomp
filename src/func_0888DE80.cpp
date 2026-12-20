struct S1;
struct S1 { char pad0[0x48]; int f48; };
extern "C" int FileBuf_Release(void*);
extern "C" int func_0888CE4C(void*);
extern "C" int LayoutRes_Unload(int);
extern "C" int TexBank_Free(int);
extern "C" int ResTable_Remove(int);
extern "C" int Mob_Delete(int);
extern "C" void func_0888DE80(S1* p0){ FileBuf_Release(((char*)p0 + 176)); func_0888CE4C(((char*)p0 + 80)); LayoutRes_Unload(0x4B); TexBank_Free(0x105); ResTable_Remove(0x22); if (!(p0->f48 == 0)) { Mob_Delete(p0->f48); } return; }
