struct P { char pad[0x50]; int f; };
extern "C" struct P *g_IfModel;
extern "C" int IfModel_IsLoaded(void){ if (g_IfModel == 0) return 1; if (g_IfModel->f == 0) return 1; return 0; }
