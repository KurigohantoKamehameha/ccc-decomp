struct S { char pad[0x290]; char v[4]; };
extern "C" void Layout_IsMotionEnd(void*);
extern "C" void func_08898888(S* s){ Layout_IsMotionEnd(s->v); }
