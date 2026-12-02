struct S { char pad[0x4C]; int f4C; int f50; };
extern "C" void func_08893FE4(int); extern "C" char D_089BC3E0[1]; extern "C" void Pak_Request(const char *, void *, int, void *, void *);
extern "C" void Beginning_RequestPack(S *s){ s->f4C = 0; s->f50 = 0xA; func_08893FE4(1); Pak_Request(D_089BC3E0, 0, -1, 0, 0); }
