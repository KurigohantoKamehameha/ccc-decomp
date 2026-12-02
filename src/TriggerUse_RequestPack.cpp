struct S { char pad[0x4C]; int a; int b; };
extern "C" char D_089BC270[1];
extern "C" void func_08893FE4(int);
extern "C" void Pak_Request(const char *, int, int, int, int);
extern "C" void TriggerUse_RequestPack(struct S *s){ s->a = 0; s->b = 10; func_08893FE4(0); Pak_Request(D_089BC270, 0, -1, 0, 0); }
