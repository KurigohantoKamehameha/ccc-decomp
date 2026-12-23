extern "C" char D_08B65670[];
extern "C" char Script_Dtor[];
extern "C" int __vec_delete(void*, int, int, void*, int, int);
extern "C" int FieldObj_DestroyScripts(void){ int r0 = __vec_delete((&D_08B65670), 0x20, 0xE0, (&Script_Dtor), 0, 0); return r0; }
