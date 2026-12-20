struct State {
    void *first,*second;
    char name[32], extra[32];
    int f48, f4C;
    float x,y,z;
    char gap5C[0x14];
    int f70, f74, f78, f7C, f80, f84, f88, f8C, f90, f94, f98, f9C, fA0, fA4;
    unsigned char fA8,fA9,fAA,fAB,fAC,fAD,fAE,fAF,fB0,fB1;
};
extern "C" void *memset(void *, int, unsigned int);
extern "C" State *CharaPackEntry_Ctor(State *s)
{
    int invalid = -1;
    s->first = 0;
    s->second = 0;
    s->f48 = invalid;
    s->x = 0;
    s->y = 0;
    s->z = 0;
    s->f70 = 0;
    s->f74 = invalid;
    s->f78 = invalid;
    s->f7C = invalid;
    s->f80 = invalid;
    s->f84 = invalid;
    s->f88 = invalid;
    s->f8C = 1;
    s->f90 = invalid;
    s->f94 = invalid;
    s->f98 = invalid;
    s->f9C = invalid;
    s->fA0 = invalid;
    s->fA4 = 0;
    s->fA8 = 0;
    s->fA9 = 0;
    s->fAA = 0;
    s->fAB = 0;
    s->fAC = 0;
    s->fAD = 0;
    s->fAE = 0;
    s->fAF = 0;
    s->fB0 = 0;
    s->fB1 = 0;
    memset(s->name, 0, 32);
    memset(s->extra, 0, 32);
    return s;
}
