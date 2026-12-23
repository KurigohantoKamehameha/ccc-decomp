struct Base { char p[0x44]; virtual ~Base(); virtual void Update(); };
struct It : Base { int a, b; };
struct S { char p[0x50]; };
struct O { It items[10]; S a, b, c; };
extern "C" void Surface_Draw(S *);
extern "C" void func_088B18F0(O *o){ Surface_Draw(&o->a); Surface_Draw(&o->b); Surface_Draw(&o->c); for (int i = 0; i < 10; i++) o->items[i].Update(); }
