typedef struct O { char p[0x2CD0]; int c8, c5, c1, c2, c4, c0, c3, c6, c7; } O;
int EventRes_GetCount(O *o, unsigned int kind)
{
    int r = 0;
    switch (kind) {
    case 8: return o->c8;
    case 0: return o->c0;
    case 1: return o->c1;
    case 2: return o->c2;
    case 3: return o->c3;
    case 4: return o->c4;
    case 5: return o->c5;
    case 6: return o->c6;
    case 7: r = o->c7; break;
    }
    return r;
}
