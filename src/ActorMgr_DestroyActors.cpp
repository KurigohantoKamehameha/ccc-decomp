extern "C" char g_ActorMgr[];
extern "C" char Actor_Dtor[];
extern "C" int __vec_delete(void*, int, int, void*, int, int);
extern "C" int ActorMgr_DestroyActors(void){ int r0 = __vec_delete((&g_ActorMgr), 0x4, 0x1C10, (&Actor_Dtor), 0, 0); return r0; }
