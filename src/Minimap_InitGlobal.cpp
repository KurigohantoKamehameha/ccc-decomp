extern "C" char D_08B655D0[];
extern "C" char D_08A2949C[];
extern "C" int MinimapFlags_Ctor(void*);
extern "C" int __record_needed_destruction(void*);
extern "C" int Minimap_InitGlobal(void){ MinimapFlags_Ctor((&D_08B655D0)); int r1 = __record_needed_destruction((&D_08A2949C)); return r1; }
