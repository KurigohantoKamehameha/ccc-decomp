extern "C" {
typedef struct O { char p[0x1C0]; void *list; } O;
extern int EventRes_GetCount(void *, int);
extern int *EventRes_GetPicture(void *, int);
int *Event_FindPicture(O *o, int id)
{
    int i;
    int *e;
    if (o->list && EventRes_GetCount(o->list, 2) > 0) {
        for (i = 0; i < 10; i++) {
            e = EventRes_GetPicture(o->list, i);
            if (e && *e == id && *e >= 0) return e;
        }
    }
    return 0;
}

}
