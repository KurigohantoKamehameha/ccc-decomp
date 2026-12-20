extern "C" void *Mem_New(int);
inline void *operator new(unsigned n) { return Mem_New(n); }
struct Node { void *data; Node *next, *prev; };
struct T { int f0; unsigned int f4; int f8; int fC; float m[16]; Node node; char pad[0x60 - 0x5C]; T() {} };
extern "C" void DList_Init(Node *); extern "C" void Vfpu_Mat4Identity(float *); extern "C" void *memcpy(void *, const void *, unsigned int); extern "C" void DList_InsertAfter(void *, Node *);
extern "C" T *func_088F5F60(int a, char *list, int c, void *mat){ T *t = new T; if (t) { DList_Init(&t->node); t->f0 = a; t->fC = c; t->f4 = 2; if (mat) { memcpy(t->m, mat, 0x40); t->f4 |= 1; } else Vfpu_Mat4Identity(t->m); t->node.data = t; DList_InsertAfter(list + 0x50, &t->node); } return t; }
