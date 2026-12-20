typedef struct EventName {
    char name[128];
    unsigned char f80;
    int f84;
} EventName;
typedef struct Mgr {
    EventName a[15];
    EventName b[15];
} Mgr;
typedef struct Save { char p0[0x38]; int area; } Save;
extern Save g_Save;
extern char D_089BD724[];
extern char D_089BD738[];
extern char D_089BD74C[];
extern char D_089BD760[];
unsigned int strlen(const char *);
int sprintf(char *, const char *, ...);
int func_088D7678(Mgr *, int);
void func_088DAA68(Mgr *, int, int);
void Event_ReleasePakById(Mgr *, int);
int func_088D794C(Mgr *, int, int);
int func_088D7638(Mgr *, int);
void Event_RequestPak(Mgr *, const char *, int, unsigned char, unsigned char);
int func_088D7754(Mgr *m, int arg)
{
    char buf[128];
    int found = 0;
    int i;
    for (i = 0; i < 15; i++) {
        int k, v;
        if (!strlen(m->b[i].name)) continue;
        k = func_088D7678(m, m->b[i].f84);
        if (k == -1) continue;
        func_088DAA68(m, m->b[i].f84, 0);
        Event_ReleasePakById(m, m->b[i].f84);
        v = func_088D794C(m, arg, k);
        if (k < 6 || k >= 9) continue;
        if (g_Save.area == 0x11) sprintf(buf, D_089BD724, k, arg);
        else if (g_Save.area == 0x12) sprintf(buf, D_089BD738, k, arg);
        else if (g_Save.area == 0x13) sprintf(buf, D_089BD74C, k, arg);
        else sprintf(buf, D_089BD760, k, arg);
        if (func_088D7638(m, v)) continue;
        found = 1;
        Event_RequestPak(m, buf, v, 0, 0);
    }
    return found;
}
