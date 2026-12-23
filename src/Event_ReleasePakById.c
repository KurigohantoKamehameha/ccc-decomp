typedef struct { char name[0x84]; int id; } Ent;
typedef struct { Ent a[15]; Ent b[15]; } O;
extern char D_089BD700[1];
unsigned int strlen(const char *); void *memset(void *, int, unsigned int); int sprintf(char *, const char *, ...);
void Pak_ReleaseByName(char *); void Pak_Release(char *); void EventRes_ClearName(O *, char *);
void Event_ReleasePakById(O *o, int id) {
    char p1[256], p2[256];
    int i;
    for (i = 0; i < 15; i++) {
        if (strlen(o->b[i].name)) {
            if (o->b[i].id != id) continue;
            memset(p1, 0, 0xFF);
            sprintf(p1, D_089BD700, o->b[i].name);
            Pak_ReleaseByName(p1);
            Pak_Release(p1);
            EventRes_ClearName(o, o->b[i].name);
        }
        if (strlen(o->a[i].name)) {
            if (o->a[i].id != id) continue;
            memset(p2, 0, 0xFF);
            sprintf(p2, D_089BD700, o->a[i].name);
            Pak_ReleaseByName(p2);
            Pak_Release(p2);
            EventRes_ClearName(o, o->a[i].name);
        }
    }
}
