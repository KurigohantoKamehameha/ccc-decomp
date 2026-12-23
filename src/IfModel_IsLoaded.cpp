struct P { char pad[0x50]; int f; };
extern "C" struct P *D_08A289C4;
extern "C" int IfModel_IsLoaded(void){ if (D_08A289C4 == 0) return 1; if (D_08A289C4->f == 0) return 1; return 0; }
