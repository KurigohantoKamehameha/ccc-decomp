/* 0x08814778 — matches SNC 1.2.7503.0 -O2 CPP. */
struct E { int state; char pad[0xC0 - 4]; };
extern "C" E *D_08B64450; extern "C" void func_08813BC8(E *);
extern "C" void func_08814778(void){ for (int i = 0; i < 50; i++) { E *e = &D_08B64450[i]; if (e->state == 1) func_08813BC8(e); } }
