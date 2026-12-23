typedef struct Layout { char p[0x60]; } Layout;
typedef struct Obj { char pad00[0x50]; Layout layout; } Obj;
extern "C" void Layout_Draw(Layout *);
extern "C" void func_088C3E18(Obj *o) { Layout_Draw(&o->layout); }
