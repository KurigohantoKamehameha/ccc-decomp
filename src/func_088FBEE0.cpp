struct T { unsigned int f0; };
extern "C" void func_08901354(T*);
extern "C" void func_088FBF20(T*);
extern "C" void func_088FBEE0(T* t){ if (t->f0 & 0x20) func_08901354(t); else func_088FBF20(t); }
