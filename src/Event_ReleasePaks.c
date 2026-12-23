typedef struct { char name[0x84]; int id; } Ent;
typedef struct { Ent a[15]; Ent b[15]; Ent c[15]; } O;
extern char D_089BD700[1];
unsigned int strlen(const char *); void *memset(void *, int, unsigned int); int sprintf(char *, const char *, ...);
void Pak_ReleaseByName(char *); void Pak_Release(char *); void EventRes_ClearName(O *, char *); void EventRes_CopyName(O *, char *, char *);
void Event_ReleasePaks(O *o) {
    char p1[256], p2[256];
    int i, j, k, m;
    for (i = 0; i < 15; i++) EventRes_ClearName(o, o->c[i].name);
    j = 0;
    for (k = 0; k < 15; k++) {
        if (strlen(o->b[k].name) && j < 15) {
            EventRes_CopyName(o, o->c[j].name, o->b[k].name);
            j++;
        }
        if (strlen(o->a[k].name) && j < 15) {
            EventRes_CopyName(o, o->c[j].name, o->a[k].name);
            j++;
        }
        if (j >= 15) break;
    }
    for (m = 0; m < 15; m++) {
        if (strlen(o->b[m].name)) {
            memset(p1, 0, 0xFF);
            sprintf(p1, D_089BD700, o->b[m].name);
            Pak_ReleaseByName(p1);
            Pak_Release(p1);
            EventRes_ClearName(o, o->b[m].name);
        }
        if (strlen(o->a[m].name)) {
            memset(p2, 0, 0xFF);
            sprintf(p2, D_089BD700, o->a[m].name);
            Pak_ReleaseByName(p2);
            Pak_Release(p2);
            EventRes_ClearName(o, o->a[m].name);
        }
    }
}
