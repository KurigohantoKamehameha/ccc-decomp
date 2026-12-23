#include "game/funcs.h"
#include "game/protos.h"
typedef struct Ent { char name[0x80]; int arg; } Ent;
typedef struct Slot { int kind; int id; char name[0x40]; int arg; } Slot;
typedef struct M {
    char p0[0x17E8];
    Ent ent[15];
    char p1FA4[0x26CC - 0x1FA4];
    Slot slot[15];
    char p2B40[0x2CE8 - 0x2B40];
    int count;
} M;
typedef struct Actor { char p0[0x14]; int id; char p18[0x8DC - 0x18]; void *f8DC; } Actor;
extern char D_089BD708[];
extern char D_089BD710[];
extern char D_089BD718[];
extern char D_089BD720[];
char *strstr(const char *, const char *);
int strcmp(const char *, const char *);
unsigned int strlen(const char *);
void *memcpy(void *, const void *, unsigned int);
int sprintf(char *, const char *, ...);
Actor *Actor_FindByMotionPath(const char *);
void CharaData_GetMotionPak(void *, int, int *, const char *, int, int);
void MotionSet_SetPak(void *, int, int);
int EventRes_AddMotion(M *m, const char *name, int arg)
{
    int idx, i, j, k, kind, found;
    Actor *a;
    if (m->count >= 15) return 0;
    idx = 0;
    for (k = 0; k < 15; k++) {
        if (m->slot[k].id < 0) break;
        idx++;
    }
    a = Actor_FindByMotionPath(name);
    kind = -1;
    if (strstr(name, D_089BD708)) kind = 5;
    else if (strstr(name, D_089BD710)) kind = 6;
    else if (strstr(name, D_089BD718)) kind = 7;
    if (kind < 0) return 1;
    if (a) {
        int t;
        m->slot[idx].kind = kind;
        m->slot[idx].id = a->id;
        m->slot[idx].arg = arg;
        CharaData_GetMotionPak(CharaData_Find(a->id), kind, &t, name, 0, 1);
        MotionSet_SetPak(a->f8DC, kind, t);
        sprintf(m->slot[idx].name, D_089BD720, name);
        m->count++;
        return 1;
    }
    found = 0;
    for (j = 0; j < 15; j++) {
        if (strcmp(m->ent[j].name, name) == 0) {
            found = 1;
            break;
        }
    }
    if (!found) {
        for (i = 0; i < 15; i++) {
            if (!strlen(m->ent[i].name)) {
                memcpy(m->ent[i].name, name, 0x80);
                m->ent[i].arg = arg;
                break;
            }
        }
    }
    return 0;
}
