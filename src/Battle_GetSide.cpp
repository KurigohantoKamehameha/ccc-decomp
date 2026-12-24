struct Side;
extern "C" void BattleSide_Ctor(Side *);
extern "C" void BattleSide_Dtor(Side *, int);

struct Side {
    int w[67];

    Side() { BattleSide_Ctor(this); }

    ~Side() { BattleSide_Dtor(this, 2); }
};

struct Battle {
    char p[0x104];
    Side side[2];

    Side *Ptr(int i)
    {
        Side *s = side;
        return s + i;
    }

    Side GetSide(int i)
    {
        if (i >= 0 && i < 2)
            return *Ptr(i);
        Side t;
        return t;
    }
};

extern "C" Battle *Battle_Get(void);

extern "C" Side Battle_GetSide(int i)
{
    Battle *b = Battle_Get();
    if (b)
        return b->GetSide(i);
    Side t;
    return t;
}
