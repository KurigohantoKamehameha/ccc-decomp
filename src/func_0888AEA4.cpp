struct S { char pad[0x120]; char v[4]; };
extern "C" void Layout_IsMotionEnd(void*);
extern "C" void func_0888AEA4(S* s){ Layout_IsMotionEnd(s->v); }
