extern "C" int ActorTextures_Release(int);
extern "C" int TexPack_Load(int, int, int);
extern "C" int ActorTextures_Load(int p0, int p1){ if (p1 == 0) { return 0; } ActorTextures_Release(p0); TexPack_Load(p1, p0, 0); return 0x1; }
