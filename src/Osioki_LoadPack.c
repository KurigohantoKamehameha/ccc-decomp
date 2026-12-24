typedef struct { char pad[0x2FC]; char sequence[0x10]; int mode; char gap[0x14]; int id; } State;
extern const char s_pack_osioki[1], Osioki_LoadAssets_method[1];
extern void Pak_Request(const char *, int, int, void *, void *);
extern int Pak_PendingCount(void);
extern const char *Osioki_MakePakPath(State *, int, unsigned char);
extern void Osioki_SetPhase(void *, int);
extern void Osioki_SetState(void *, const char *, void *);
void Osioki_LoadPack(State *s)
{
    switch (s->mode) {
    case 0:
        Pak_Request(s_pack_osioki, 0, -1, 0, 0);
        Pak_Request(Osioki_MakePakPath(s, s->id, 0), 0, -1, 0, 0);
        Osioki_SetPhase(s->sequence, 1);
        break;
    case 1:
        if (!Pak_PendingCount())
            Osioki_SetState(s->sequence, Osioki_LoadAssets_method, 0);
        break;
    }
}
