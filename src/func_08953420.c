typedef struct T { char p0[0xC]; void **tex; char p10[0xF]; unsigned char n; } T;
typedef struct C { T *t; int id; int wrap; } C;
extern C D_08AF0C9C;
signed char func_08956E54(void *);
void func_08956D48(void *, signed char);
void sceGuTexFunc(int, int);
void sceGuTexMapMode(int, int, int);
void sceGuTexWrap(int, int);
void sceGuTexFilter(int, int);
void func_08996F7C(int, int);
void func_08953420(T *t, int id, int unused, int wrap)
{
    int i;
    C *c;
    if (t == 0) return;
    c = &D_08AF0C9C;
    if (c->t == t && c->id == id && c->wrap == wrap) return;
    for (i = 0; i < t->n; i++) {
        if (func_08956E54(t->tex[i]) == id) {
            sceGuTexFunc(0, 1);
            sceGuTexMapMode(0, 0, 0);
            sceGuTexWrap(wrap, wrap);
            sceGuTexFilter(1, 1);
            func_08996F7C(1, -1);
            func_08956D48(t->tex[i], id);
            c->t = t;
            c->id = id;
            c->wrap = wrap;
            break;
        }
    }
}
