typedef struct { char pad[0x2FC]; char sequence[0x10]; int mode; char gap[0x14]; int id; } State;
extern const char D_089B8AF4[1], D_089B8AB8[1];
extern void Pak_Request(const char *, int, int, void *, void *);
extern int Pak_PendingCount(void);
extern const char *Osioki_MakePakPath(State *, int, unsigned char);
extern void func_089A2B88(void *, int);
extern void func_089A2B48(void *, const char *, void *);
void Osioki_LoadPack(State *s)
{
    switch (s->mode) {
    case 0:
        Pak_Request(D_089B8AF4, 0, -1, 0, 0);
        Pak_Request(Osioki_MakePakPath(s, s->id, 0), 0, -1, 0, 0);
        func_089A2B88(s->sequence, 1);
        break;
    case 1:
        if (!Pak_PendingCount())
            func_089A2B48(s->sequence, D_089B8AB8, 0);
        break;
    }
}
