struct T { int w0; unsigned int flags; int w[25]; int turnLimit; int x[7]; };
void Field_GetBattleParam(struct T *); void Field_SetBattleParam(struct T *);
void BattleStart_SetFlags(int a)
{
    struct T t, u;
    Field_GetBattleParam(&u);
    t = u;
    switch (a) {
    case 1:
        t.flags |= 8;
        break;
    case 2:
        t.flags |= 0x2000;
        break;
    case 3:
        t.flags |= 0x48;
        break;
    }
    Field_SetBattleParam(&t);
}
