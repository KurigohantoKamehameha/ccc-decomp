extern "C" int func_088E3BD8(void*, int);
extern "C" int MaterialAnim_Dtor(void*, int);
extern "C" int Motion_Dtor(void*, int);
extern "C" int func_088FAA88(void*, int);
extern "C" int UvAnimData_Dtor(void*, int);
extern "C" int func_088FB1C4(void*, int);
extern "C" int Mem_Free(int);
extern "C" void FieldModelSlot_Dtor(int p0, int p1){ if (!(p0 == 0)) { func_088E3BD8(((char*)p0 + 640), 0x2); MaterialAnim_Dtor(((char*)p0 + 628), 0x2); Motion_Dtor(((char*)p0 + 620), 0x2); func_088FAA88(((char*)p0 + 612), 0x2); UvAnimData_Dtor(((char*)p0 + 576), 0x2); func_088FB1C4(((char*)p0 + 16), 0x2); if (!((p1 & 0x1) == 0)) { Mem_Free(p0); } } return; }
