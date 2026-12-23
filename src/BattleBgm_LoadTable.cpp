extern "C" int D_08A28440;
extern "C" char D_08A28448[];
extern "C" int D_08A28444;
extern "C" int File_Load(int, int, void*, int, int, int);
extern "C" int BattleBgm_LoadTable(void){ int r0 = File_Load(D_08A28440, 0, (&D_08A28448), -1, 0, 0); D_08A28444 = r0; return 0x1; }
