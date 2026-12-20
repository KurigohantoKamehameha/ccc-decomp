struct S1;
struct S1 { char pad0[0x34]; unsigned char f34; char pad35[0x17]; int f4C; };
extern "C" S1* D_08A29524;
extern "C" int Mob_Delete(int);
extern "C" int MenuIndicator_Release(void*);
extern "C" void Select_Close(void){ if (!(D_08A29524 == 0)) { Mob_Delete(D_08A29524->f4C); MenuIndicator_Release(((char*)D_08A29524 + 80)); D_08A29524->f34 = 0x1; D_08A29524 = 0; } return; }
