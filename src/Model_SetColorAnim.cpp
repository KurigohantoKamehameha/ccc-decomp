struct T { char pad[0x1A0]; int f1A0; };
extern "C" void Model_SetColorAnim(T* t, int v){ t->f1A0 = v; }
