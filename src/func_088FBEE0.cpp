struct T { unsigned int f0; };
extern "C" void Model_DrawSorted(T*);
extern "C" void func_088FBF20(T*);
extern "C" void func_088FBEE0(T* t){ if (t->f0 & 0x20) Model_DrawSorted(t); else func_088FBF20(t); }
