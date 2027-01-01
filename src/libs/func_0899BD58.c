extern int D_08A2C490;
extern int D_08AF4878[];
#ifdef CCC_BIG_ENDIAN
extern int func_0899BF44(int, int, void *);
#else
extern long long func_0899BF44(int, int, void *);
#endif
extern unsigned short sceSsNote2Pitch(unsigned short, short, unsigned short, short);
typedef struct
{
    int f0;
    int f4;
    int f8;
    int fC[4];
    int f1C;
    int f20;
    char p[0x18];
    signed char f3C;
    unsigned char f3D;
    signed char f3E;
    char q[0xD];
    unsigned char f4C;
    unsigned char f4D;
    char r[2];
    int f50;
    int f54;
} V;
int func_0899BD58(unsigned ch, int a1, int vel, unsigned note, int base, unsigned mode, int id, int *adj, V *v)
{
    int r;
    int pitch;
    if (D_08A2C490 == -1)
    {
        return 0x80450001;
    }
    if (note >= 0x80u)
    {
        if (note != 0xFF)
        {
            return 0x8045000A;
        }
    }
    if (mode >= 2u)
    {
        return 0x8045000A;
    }
    if (ch >= 0x80u)
    {
        return 0x80450002;
    }
    if (D_08AF4878[ch] == 0)
    {
        return 0x80450002;
    }
    r = (int) func_0899BF44(ch, a1, v->fC);
    if (r != 0)
    {
        return r;
    }
    v->f4D = note;
    v->f4C = vel;
    if (v->f4D != 0xFF)
    {
        pitch = sceSsNote2Pitch(v->f3D, (v->f3E * 127) / 100, v->f4D, (v->f3C * 127) / 100);
        pitch = (v->f1C * pitch) / 44100u;
        pitch += adj[1];
        pitch = pitch > 0x4000 ? 0x4000 : pitch;
        pitch = pitch < 1 ? 1 : pitch;
        v->f20 = pitch;
    }
    else
    {
        pitch = base + adj[1];
        pitch = pitch > 0x4000 ? 0x4000 : pitch;
        pitch = pitch < 1 ? 1 : pitch;
        v->f20 = pitch;
    }
    v->f50 = adj[0];
    v->f54 = adj[1];
    v->f0 = id;
    v->f4 = ch;
    v->f8 = mode;
    return 0;
}
