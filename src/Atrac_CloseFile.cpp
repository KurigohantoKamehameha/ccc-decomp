struct S { char pad[0x34]; void *f34; int f38; };
extern "C" void File_WaitClose(void *); extern "C" void func_0897AC98(void *);
template<class T> struct R { T *p; R(T *q) : p(q) {} };
extern "C" void Atrac_CloseFile(S *s){ if (!s->f38) { R<S> r(s); File_WaitClose(r.p->f34); func_0897AC98(r.p->f34); } }
