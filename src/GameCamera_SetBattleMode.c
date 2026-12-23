typedef struct { char pad[0x3DC]; int mode; int prev; } Obj;
void GameCamera_SetBattleMode(Obj *o, int mode)
{
    if (o->mode != mode) {
        o->prev = o->mode;
        o->mode = mode;
        switch (o->mode) {
        case 0: break;
        case 1: break;
        case 2: break;
        case 3: break;
        case 4: break;
        }
    }
}
