struct S1;
struct S1 { int f0; char pad4[0x1F0]; int f1F4; char pad1F8[0x4]; int f1FC; char pad200[0x4]; int f204; int f208; char pad20C[0x4]; int f210; int f214; };
extern "C" int Mem_FreeHeap3(int);
extern "C" int Model_FreeMaterialTweens(S1*);
extern "C" int Model_FreeBoneTweens(S1*);
extern "C" void Model_ReleaseDrawLists(S1* p0){ if (!(p0->f214 == 0)) { Mem_FreeHeap3(p0->f214); p0->f214 = 0; } if (!(p0->f210 == 0)) { Model_FreeMaterialTweens(p0); Mem_FreeHeap3(p0->f210); p0->f210 = 0; } if (!(p0->f1F4 == 0)) { Mem_FreeHeap3(p0->f1F4); p0->f1F4 = 0; } if (!(p0->f1FC == 0)) { Mem_FreeHeap3(p0->f1FC); p0->f1FC = 0; } if (!(p0->f208 == 0)) { Mem_FreeHeap3(p0->f208); p0->f208 = 0; } if (!(p0->f204 == 0)) { Model_FreeBoneTweens(p0); Mem_FreeHeap3(p0->f204); p0->f204 = 0; } p0->f0 = (p0->f0 & -33); return; }
