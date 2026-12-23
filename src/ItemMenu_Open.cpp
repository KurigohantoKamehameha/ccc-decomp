struct T; struct P2 { int a, b; };
extern "C" T *D_08A28B28; extern "C" P2 D_08B64FF8;
extern "C" void *Mem_New(unsigned); extern "C" void ItemMenu_Ctor(T *);
extern "C" bool ItemMenu_Open(void){ if (!D_08A28B28) { T *r = 0; T *p = (T *)Mem_New(0xAD0); if (p) { ItemMenu_Ctor(p); r = p; } D_08A28B28 = r; D_08B64FF8.a = 0; D_08B64FF8.b = 0; } return D_08A28B28 != 0; }
