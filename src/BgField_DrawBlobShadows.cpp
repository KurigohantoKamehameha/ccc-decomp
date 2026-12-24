extern "C" int ActorMgr_DrawBlobShadows(int, int, int, int);
extern "C" int BgField_DrawBlobShadows(int a, int b, int c, int d){ return ActorMgr_DrawBlobShadows(a, b, c, d); }
