struct B { char pad[0x34]; char f34; char pad35[0x44 - 0x35]; virtual ~B(); };
struct P2 { int a; int b; };
struct S { char pad[0x1AC]; B *f1AC; };
extern "C" void func_08817A90(void); extern "C" void NpcPack_Release(void);
extern "C" void Layout_Release(void *); extern "C" void FileRef_Free(void *);
extern "C" P2 D_08B65658; extern "C" void *g_Sound; extern "C" void Sound_FreeBank(void *, int);
extern "C" void MyRoom_FreeTexBank(S *); extern "C" void TexBank_Free(int); extern "C" void ResTable_Remove(int); extern "C" void LayoutRes_Unload(int);
extern "C" char D_089BCDC0[1]; extern "C" void MyRoom_SetState(void *, void *, int);
extern "C" void MyRoom_Unload(S *s){ if (s->f1AC) s->f1AC->f34 = 1; if (s->f1AC) { delete s->f1AC; s->f1AC = 0; } func_08817A90(); NpcPack_Release(); Layout_Release((char *)s + 0xB0); Layout_Release((char *)s + 0x50);
 FileRef_Free(&D_08B65658); D_08B65658.a = 0; D_08B65658.b = 0; FileRef_Free(&D_08B65658);
 Sound_FreeBank(g_Sound, 4); Sound_FreeBank(g_Sound, 0x58); MyRoom_FreeTexBank(s);
 TexBank_Free(0x299); ResTable_Remove(0x442); LayoutRes_Unload(0x445); LayoutRes_Unload(0x442);
 MyRoom_SetState((char *)s + 0x110, D_089BCDC0, 0); }
