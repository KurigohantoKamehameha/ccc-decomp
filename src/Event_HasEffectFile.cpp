extern "C" {
typedef struct E { int f0; int id; } E;
typedef struct O { char p[0x1C0]; void *list; } O;
extern int EventRes_GetCount(void *, int);
extern E *EventRes_GetEffectFile(void *, int);
int Event_HasEffectFile(O *o, int id)
{
    int r = 0;
    int i;
    if (EventRes_GetCount(o->list, 4) > 0) {
        for (i = 0; i < 15; i++) {
            if (EventRes_GetEffectFile(o->list, i)->id == id) {
                r = 1;
                break;
            }
        }
    }
    return r;
}

}
