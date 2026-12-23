struct O { unsigned int f0; int pad[3]; void* f10; };
extern "C" void Model_AdvanceMotion(void*);
extern "C" void Model_UpdateMotion(void*);
extern "C" int Model_IsMotionDone(void*);
extern "C" void MotionSet_Update(O* o, int on){ if (on) Model_AdvanceMotion(o->f10); else Model_UpdateMotion(o->f10); if (Model_IsMotionDone(o->f10)) o->f0 |= 2; }
