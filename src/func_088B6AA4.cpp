struct S { char p[0xC]; void *mob; };
extern "C" void *LayoutRes_Find(void *);
extern "C" int Mob_CreateVars(void *);
extern "C" void Mob_SetVar(void *, int, int);
template<class T> struct R { T *p; R(T *q) : p(q) {} };
extern "C" void func_088B6AA4(S *s, int id, int v)
{
    if (id >= 0) {
        void *m = LayoutRes_Find(s->mob);
        if (m) {
            R<void> saved(m);
            int ok = Mob_CreateVars(m);
            m = saved.p;
            if (ok)
                Mob_SetVar(m, id, v);
        }
    }
}
