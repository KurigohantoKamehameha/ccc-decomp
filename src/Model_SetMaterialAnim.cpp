struct T { char pad[0x1B0]; int f1B0; };
extern "C" void Model_SetMaterialAnim(T* t, int v){ t->f1B0 = v; }
