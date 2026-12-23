struct T { unsigned int f0; };
extern "C" void Model_DrawSorted(T*);
extern "C" void Model_DrawMeshes(T*);
extern "C" void Model_Draw(T* t){ if (t->f0 & 0x20) Model_DrawSorted(t); else Model_DrawMeshes(t); }
