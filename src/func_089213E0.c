typedef struct V2 { float x, y; } V2;
typedef struct Obj { char p[0xDC]; void (*fn)(); int pE0; V2 *arg; } Obj;
Obj *func_08956708(int, int, void (*)());
void func_0895B1CC();
void func_0896D014();
void func_0896D030();
void func_089211B4(Obj *);
Obj *func_089213E0(int kind, int mode, V2 *v)
{
    Obj *o = func_08956708(kind, 1, func_0895B1CC);
    if (o) {
        func_089211B4(o);
        if (v->x != 0.0f || v->y != 0.0f) {
            switch (mode) {
            case 0:
                o->fn = func_0896D014;
                o->arg = v;
                break;
            case 1:
                o->fn = func_0896D030;
                o->arg = v;
                break;
            }
        }
    }
    return o;
}
