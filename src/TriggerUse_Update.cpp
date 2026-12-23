struct Mob { unsigned int flags; void *model; };
struct O { char pad[0x34]; unsigned char done; char pad1[0x48 - 0x35]; Mob *mob; int state; int sub; };
extern "C" int Pak_PendingCount(void);
extern "C" void TriggerUse_LoadAssets(O *);
extern "C" void Mob_Play(Mob *, int, int, int);
extern "C" void func_088E6D64(Mob *);
extern "C" void func_088E48E4(void *, int, int *, int *);
extern "C" void TriggerUse_PlaySe(O *);
extern "C" void TriggerUse_Update(O *o)
{
    switch (o->state) {
    case 0:
        if (Pak_PendingCount() != 0) break;
        TriggerUse_LoadAssets(o);
        o->state = 10;
    case 10:
        switch (o->sub) {
        case 10:
            Mob_Play(o->mob, -1, 0, 0);
            o->sub = 11;
            break;
        case 11:
            if (o->mob->flags & 2) {
                o->done = 1;
                o->state = 20;
                return;
            }
            break;
        }
        func_088E6D64(o->mob);
        func_088E48E4(o->mob->model, 0, 0, 0);
        TriggerUse_PlaySe(o);
        break;
    }
}
