struct S1;
struct S1 { char pad0[0x34]; unsigned char f34; };
extern "C" int Script_Release(void*);
extern "C" int ScriptTask_Release(S1* p0){ int r0 = Script_Release(((char*)p0 + 80)); p0->f34 = 0x1; return r0; }
