struct S { char pad[0x50]; char v[4]; };
extern "C" void Layout_IsMotionEnd(void*);
extern "C" void func_08878798(S* s){ Layout_IsMotionEnd(s->v); }
