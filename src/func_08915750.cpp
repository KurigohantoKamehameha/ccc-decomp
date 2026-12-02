struct S1;
struct S1 { char pad0[0x60C]; int f60C; char pad610[0x4]; int f614; char pad618[0x4]; int f61C; char pad620[0x4]; int f624; char pad628[0x4]; int f62C; };
extern "C" int File_Free(int);
extern "C" void func_08915750(S1* p0){ if (!(p0->f62C == 0)) { File_Free(p0->f62C); p0->f62C = 0; } if (!(p0->f60C == 0)) { File_Free(p0->f60C); p0->f60C = 0; } if (!(p0->f614 == 0)) { File_Free(p0->f614); p0->f614 = 0; } if (!(p0->f61C == 0)) { File_Free(p0->f61C); p0->f61C = 0; } if (!(p0->f624 == 0)) { File_Free(p0->f624); p0->f624 = 0; } return; }
