struct T { unsigned int f0; };
extern "C" void func_08904584(T*);
extern "C" void func_08905040(T*);
extern "C" void func_088FBE10(T* t){ if (t->f0 & 0x20) { func_08904584(t); func_08905040(t); } }
