typedef struct { char name[0x84]; int id; } Ent;
typedef struct { Ent a[15]; Ent b[15]; Ent c[15]; } O;
void Event_RequestPak(O *, const char *, int, int, int);
int func_088D72D8(O *, int);
void func_088DAA68(O *, int, int);
void func_088D721C(O *, char *, char *);
void Event_ReleasePakById(O *, int);
void func_088D71E0(O *, char *);
void func_088D6908(O *o, const char *name) {
    int i, k, m;
    int found = 0;
    for (i = 0; i < 15; i++) {
        if (o->b[i].id == 0) { found = 1; break; }
    }
    if (!found) {
        Event_RequestPak(o, name, 0, 0, 0);
        return;
    }
    for (k = 0; k < 15; k++) {
        if (o->b[k].id != -1 && func_088D72D8(o, o->b[k].id)) {
            if (o->b[k].id) func_088DAA68(o, o->b[k].id, 1);
            else func_088DAA68(o, o->b[k].id, 1);
            func_088D721C(o, o->c[k].name, o->b[k].name);
            Event_ReleasePakById(o, o->b[k].id);
        }
    }
    Event_RequestPak(o, name, 0, 0, 0);
    for (m = 0; m < 15; m++) {
        if (o->c[m].id != -1) {
            if (func_088D72D8(o, o->c[m].id) && o->c[m].id) Event_RequestPak(o, o->c[m].name + 5, o->c[m].id, 0, 0);
            func_088D71E0(o, o->c[m].name);
        }
    }
}
