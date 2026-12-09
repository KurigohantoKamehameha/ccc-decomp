struct Base { char p[0x44]; virtual ~Base(); virtual void Update(); };
struct It : Base { int a, b; };
struct S { char p[0x50]; };
struct O { It items[10]; S a, b, c; };
extern "C" void func_088B9680(S *);
extern "C" void func_088B18F0(O *o){ func_088B9680(&o->a); func_088B9680(&o->b); func_088B9680(&o->c); for (int i = 0; i < 10; i++) o->items[i].Update(); }
