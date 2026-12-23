struct Flags {
    char a, b, c, d;
    void set(char a_, char b_, char c_, char d_) { a = a_; b = b_; c = c_; d = d_; }
};
struct Obj {
    char pad[0x1C0];
    Flags flags;
};
struct S1 {
    char pad[0x168];
    Obj *obj;
};
extern "C" S1 *FieldObj_FindByName(int, int);

extern "C" void FieldObj_SetHidden(int a, int b, int hide)
{
    S1 *s = FieldObj_FindByName(a, b);
    if (!s) return;
    Obj *o = s->obj;
    if (!o) return;
    if (hide) o->flags.set(0, 0, 0, 0);
    else o->flags.set(1, 1, 1, 1);
}
