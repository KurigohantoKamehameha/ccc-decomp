struct S { char pad[0x290]; char v[4]; };
extern "C" void Layout_IsMotionEnd(void*);
extern "C" void func_0889880C(S* s){ Layout_IsMotionEnd(s->v); }
