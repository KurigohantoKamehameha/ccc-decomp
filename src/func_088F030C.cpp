struct C { char pad[0x44]; void* vt; };
extern "C" void* Mem_New(unsigned int);
extern "C" void List_Init(C*, int);
extern "C" void List_PushBack(void*, C*);
extern "C" void func_0890F160(C*, int);
extern "C" char D_08A2D4B0[];
extern "C" void* D_08A29A48;
extern "C" C* D_08A29830;
extern "C" void func_088F030C(void){ C* r = 0; C* p = (C*)Mem_New(0x48); if (p) { List_Init(p, 0); p->vt = D_08A2D4B0; List_PushBack(D_08A29A48, p); func_0890F160(p, 4); r = p; } D_08A29830 = r; }
