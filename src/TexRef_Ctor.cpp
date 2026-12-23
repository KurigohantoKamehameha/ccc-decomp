struct Q { int a[5]; void* p; };
extern "C" Q* TexRef_Ctor(Q* q){ q->p = 0; return q; }
