struct Mob {
    unsigned int flags;
    void *parts;
};
struct Area {
    char pad0[0x34];
    unsigned char done;
    char pad35[0x13];
    Mob *mob;
    int state;
    int step;
};
extern "C" int Pak_PendingCount(void);
extern "C" void TriggerGet_LoadAssets(Area *);
extern "C" void Mob_Play(Mob *, int, int, int);
struct Pad { char p[0x54]; int f54; };
extern "C" Pad g_Pad;
inline bool Idle() { return g_Pad.f54 == 0; }
extern "C" void func_088E6D64(Mob *);
extern "C" void func_088E48E4(void *, int, int, int);
extern "C" void func_088C545C(Area *);

extern "C" void func_088C5554(Area *a)
{
    switch (a->state) {
    case 0:
        if (Pak_PendingCount()) return;
        TriggerGet_LoadAssets(a);
        a->state = 10;
    case 10:
        switch (a->step) {
        case 10:
            Mob_Play(a->mob, -1, 0, 0);
            a->step = 11;
            break;
        case 11:
            if (a->mob->flags & 2) a->step = 12;
            break;
        case 12:
            if (Idle()) {
                Mob_Play(a->mob, -1, 1, 0);
                a->step = 13;
            }
            break;
        case 13:
            if (a->mob->flags & 2) {
                a->done = 1;
                a->state = 20;
                return;
            }
            break;
        }
        func_088E6D64(a->mob);
        func_088E48E4(a->mob->parts, 0, 0, 0);
        if (a->step == 11) func_088C545C(a);
        break;
    }
}
