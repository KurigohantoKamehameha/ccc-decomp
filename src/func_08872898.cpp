struct E { int id, a; char b[4]; int c, key; bool Is(int i, int k) const { return id == i && key == k; } };
extern "C" { extern const E D_089B47F8[36], D_089B4BC8[4]; void func_0887269C(E *); }
extern "C" E func_08872898(int id, int key, bool alt)
{
    E r;
    func_0887269C(&r);
    if (alt) {
        for (unsigned int i = 0; i < 4; i++) {
            const E *e = &D_089B4BC8[i];
            if (e->id == id && e->key == key) {
                r = D_089B4BC8[i];
                break;
            }
        }
    } else {
        for (unsigned int i = 0; i < 36; i++) {
            const E *e = &D_089B47F8[i];
            if (e->id == id && e->key == key) {
                r = D_089B47F8[i];
                break;
            }
        }
    }
    return r;
}
