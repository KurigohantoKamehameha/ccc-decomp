struct T { unsigned int f0; };
extern "C" void Model_UpdateBoneTweens(T*);
extern "C" void Model_UpdateMaterialTweens(T*);
extern "C" void func_088FBE10(T* t){ if (t->f0 & 0x20) { Model_UpdateBoneTweens(t); Model_UpdateMaterialTweens(t); } }
