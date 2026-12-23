struct U { char p[0x1364]; unsigned char dead; };
struct B { char p[0xF4]; U *units[4]; };
inline U *Get(U **v, int i) { if (i < 0 || i >= 4) return 0; return v[i]; }
extern "C" int Battle_HasDeadUnit(B *b)
{
    int r = 0;
    for (int i = 0; i < 4; i++) {
        int has = Get(b->units, i) != 0;
        if (has) {
            U *GetValue = Get(b->units, i);
            if (GetValue->dead)
                r = 1;
        }
    }
    return r;
}
