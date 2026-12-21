typedef struct { float x, y, z; } __attribute__((aligned(16))) V3;
typedef struct { char p[0x20]; V3 pos; } Obj;
typedef struct { char p[0x14]; int f14; } Anim;
typedef struct { char p[8]; Anim *f8; } Model;
typedef struct Actor { char p0[0x14]; int f14; char p18[0x430 - 0x18]; Obj o; char p460[0x8DC - 0x460]; Model *f8DC; char p8E0[0xAA0 - 0x8E0]; int fAA0; } Actor;
typedef struct Script { char p0[8]; union { int *pc; char *str; } u; } Script;
typedef struct Node { struct Item *data; struct Node *next; } Node;
typedef struct Item { char p[0x20]; unsigned int f20; } Item;
typedef struct { Node head; char rest[0x1C10 - 8]; } List;
typedef struct { char p[0x91C]; List lists[4]; } ActorMgr;
typedef struct { char p[0x90]; short f90; } Mdl;
struct Cam { char p[0x561]; unsigned char f561; void Set561(bool v) { f561 = v; } };
extern "C" ActorMgr g_ActorMgr;
extern "C" Cam *D_08A27468;
typedef struct { char p[0x34]; int f34, f38, f3C, f40; int f44, f48, f4C; int f50, f54, f58; } EvCfg;
extern "C" EvCfg g_GameState;
extern "C" char D_08A1F270[1], D_08A1F284[1];
extern "C" unsigned int strlen(const char *s);
extern "C" void *memset(void *p, int c, unsigned int n);
extern "C" int sprintf(char *b, const char *f, ...);
extern "C" void Event_Setup(int a);
extern "C" int *Event_Get(void);
extern "C" void Event_LoadPak(int *e, int *name);
extern "C" void func_08805710(int a);
extern "C" void func_088D8EE8(int *e);
extern "C" int func_088D8F68(int *e);
extern "C" void func_088D9018(int *e);
extern "C" void func_088D8CD8(int *e, int a);
extern "C" Actor *Actor_FindByName(int *name);
extern "C" char *Chara_GetSlot(int a);
extern "C" void CharaData_Find(int a);
extern "C" int func_088F7EEC(char *b, int a);
extern "C" void func_088F8384(Model *m, int a, int b);
extern "C" void func_088F80EC(int a);
extern "C" void func_088D8B50(int *e, int a);
extern "C" void func_088D8C04(int *e, int a);
extern "C" void func_0881E6F4(int a, int b, int c);
extern "C" void func_0881E7B0(int a);
extern "C" void Event_FormatPakName(int *e, int a);
extern "C" void Event_RequestCharaPak(int *e, int a, int b, int c, int d);
extern "C" void Event_RequestSakuraPak(int *e, int a);
extern "C" void Actor_GetPos(Actor *a, V3 *p);
extern "C" float func_08919B6C(V3 *a, V3 *b);
extern "C" void func_088D8DE0(int *e, int a, V3 *p, float f);
extern "C" void func_088D9098(int *e);
extern "C" int func_08820D2C(int *name);
extern "C" void func_088D90B4(int *e, int a, int b);
extern "C" void func_08817814(void);
extern "C" int func_0895B290(int id);
extern "C" Mdl *func_0895B2C8(int id, int i);
extern "C" void func_088D8118(int *e, int a);
extern "C" void func_088D84B0(int *e, int a);
extern "C" void func_088D87AC(int *e, int a);
extern "C" int func_088D8AF8(int *e);
extern "C" void func_088D8CAC(int *e, int a);
extern "C" void func_088D82AC(int *e, int a);
extern "C" void func_088D8380(int *e, int a);
extern "C" void func_088D9168(int *e, unsigned char a);
extern "C" void func_088D9208(int *e);
extern "C" void func_088D9174(int *e);
extern "C" void func_088D92B4(int *e);
#define SKIP_STR1() do { int n_; s->u.pc = (int *)((char *)s->u.pc + (((((n_ = strlen(s->u.str + 4) + 1) + 3) & ~3) / 4) * sizeof(int) + sizeof(int))); } while (0)
extern "C" int *ScriptOp_Event(Script *s)
{
    int *e;
    int *pc;
    int v;
    int id;
    int *name;
    char buf[256];
    switch ((s->u.pc[0] >> 8) & 0xFF) {
    case 0:
        Event_Setup(s->u.pc[1]);
        s->u.pc += 2;
        break;
    case 1:
        if (Event_Get()) return 0;
        s->u.pc += 1;
        break;
    case 2:
        e = Event_Get();
        if (e) {
            Event_LoadPak(e, s->u.pc + 1);
            func_08805710(1);
        }
        {
            int n;
            s->u.pc = (int *)((char *)s->u.pc + (((((n = strlen(s->u.str + 4) + 1) + 3) & ~3) / 4) * sizeof(int) + sizeof(int)));
        }
        break;
    case 3:
        e = Event_Get();
        if (!e) break;
        switch (*e) {
        case 1:
        case 2:
            return 0;
        case 4:
            s->u.pc += 1;
            break;
        }
        break;
    case 4:
        e = Event_Get();
        if (e) func_088D8EE8(e);
        s->u.pc += 1;
        break;
    case 5:
        e = Event_Get();
        if (e) {
            if (!func_088D8F68(e)) return 0;
        }
        s->u.pc += 1;
        break;
    case 6:
        e = Event_Get();
        if (e) func_088D9018(e);
        s->u.pc += 1;
        break;
    case 7: {
        v = s->u.pc[2];
        e = Event_Get();
        if (e) func_088D8CD8(e, v);
        s->u.pc += 3;
        break;
    }
    case 8: {
        Actor *a = Actor_FindByName(s->u.pc + 1);
        if (a) {
            memset(buf, 0, 0xFF);
            if (a->fAA0 >= 0) sprintf(buf, D_08A1F270, Chara_GetSlot(a->f14), a->fAA0);
            else sprintf(buf, D_08A1F284, Chara_GetSlot(a->f14));
            CharaData_Find(a->f14);
            {
                int h = func_088F7EEC(buf, 0);
                func_088F8384(a->f8DC, 5, h);
            }
        }
        SKIP_STR1();
        break;
    }
    case 9: {
        Actor *a = Actor_FindByName(s->u.pc + 1);
        if (a) {
            int x = a->f8DC->f8->f14;
            if (x) {
                func_088F80EC(x);
                a->f8DC->f8->f14 = 0;
            }
        }
        SKIP_STR1();
        break;
    }
    case 10: {
        v = s->u.pc[2];
        e = Event_Get();
        if (e) func_088D8B50(e, v);
        s->u.pc += 3;
        break;
    }
    case 11: {
        v = s->u.pc[2];
        e = Event_Get();
        if (e) func_088D8C04(e, v);
        s->u.pc += 3;
        break;
    }
    case 12: {
        Actor *a = Actor_FindByName(s->u.pc + 1);
        if (a) func_0881E6F4(a->f14, 0, a->fAA0);
        SKIP_STR1();
        break;
    }
    case 13: {
        Actor *a = Actor_FindByName(s->u.pc + 1);
        if (a) func_0881E7B0(a->f14);
        SKIP_STR1();
        break;
    }
    case 14:
        Event_Get();
        s->u.pc += 1;
        break;
    case 15: {
        v = s->u.pc[1];
        e = Event_Get();
        if (e) Event_FormatPakName(e, v);
        s->u.pc += 2;
        break;
    }
    case 16: {
        v = s->u.pc[1];
        e = Event_Get();
        if (e) Event_RequestCharaPak(e, v, 0, -1, 0);
        s->u.pc += 2;
        break;
    }
    case 17: {
        v = s->u.pc[1];
        e = Event_Get();
        if (e) Event_RequestSakuraPak(e, v);
        s->u.pc += 2;
        break;
    }
    case 18: {
        int v = s->u.pc[1];
        s->u.pc += 2;
        Actor *a = Actor_FindByName(s->u.pc);
        e = Event_Get();
        if (e) {
            if (a) {
                V3 pos;
                V3 dir;
                V3 fwd;
                Actor_GetPos(a, &pos);
                {
                    Obj *o = &a->o;
                    float x = o->pos.x;
                    float y = o->pos.y;
                    float z = o->pos.z;
                    dir.x = x;
                    dir.y = y;
                    dir.z = z;
                }
                fwd.x = 0.0f;
                fwd.y = 0.0f;
                fwd.z = 1.0f;
                func_088D8DE0(e, v, &pos, func_08919B6C(&fwd, &dir));
            }
        }
        SKIP_STR1();
        break;
    }
    case 19:
        {
            int *p = s->u.pc;
            int x = p[1];
            int y = p[2];
            int z = p[3];
            g_GameState.f50 = x;
            g_GameState.f54 = y;
            g_GameState.f58 = z;
        }
        s->u.pc += 4;
        break;
    case 20:
        {
            int *p = s->u.pc;
            int x = p[1];
            float y = ((float *)p)[2];
            int z = p[3];
            g_GameState.f44 = x;
            g_GameState.f48 = (int)y;
            g_GameState.f4C = z;
        }
        s->u.pc += 4;
        break;
    case 21:
        {
            int *p = s->u.pc;
            int x = p[1];
            int y = p[2];
            int z = p[3];
            int w = p[4];
            g_GameState.f34 = x;
            g_GameState.f38 = y;
            g_GameState.f3C = z;
            g_GameState.f40 = w;
        }
        s->u.pc += 5;
        break;
    case 22:
        e = Event_Get();
        if (e) func_088D9098(e);
        s->u.pc += 1;
        break;
    case 23: {
        name = s->u.pc + 1;
        int n;
        s->u.pc += (((n = strlen((const char *)name) + 1) + 3) & ~3) / 4;
        int v = s->u.pc[1];
        id = func_08820D2C(name);
        e = Event_Get();
        if (e) func_088D90B4(e, id, v);
        s->u.pc += 2;
        break;
    }
    case 24:
        func_08817814();
        s->u.pc += 1;
        break;
    case 25: {
        int ids[3];
        int i, j;
        int on = 0;
        ids[0] = 0x11F4000;
        ids[1] = 0x11F4001;
        ids[2] = 0x11F4002;
        for (i = 0; i < 3; i++) {
            for (j = 0; ; j++) {
                Mdl *m;
                if (j >= func_0895B290(ids[i])) break;
                m = func_0895B2C8(ids[i], j);
                if (m) m->f90 = (m->f90 & ~0x400) | (on << 10);
            }
        }
        s->u.pc += 1;
        break;
    }
    case 26: {
        int ids[3];
        int i, j;
        int on = 1;
        ids[0] = 0x11F4000;
        ids[1] = 0x11F4001;
        ids[2] = 0x11F4002;
        for (i = 0; i < 3; i++) {
            for (j = 0; ; j++) {
                Mdl *m;
                if (j >= func_0895B290(ids[i])) break;
                m = func_0895B2C8(ids[i], j);
                if (m) m->f90 = (m->f90 & ~0x400) | (on << 10);
            }
        }
        s->u.pc += 1;
        break;
    }
    case 27: {
        v = s->u.pc[1];
        e = Event_Get();
        if (e) func_088D8118(e, v);
        s->u.pc += 2;
        break;
    }
    case 28:
        e = Event_Get();
        if (!e) break;
        switch (*e) {
        case 1:
        case 2:
            return 0;
        case 4:
            s->u.pc += 1;
            break;
        }
        break;
    case 29: {
        v = s->u.pc[1];
        e = Event_Get();
        if (e) func_088D84B0(e, v);
        s->u.pc += 2;
        break;
    }
    case 30: {
        v = s->u.pc[1];
        e = Event_Get();
        if (e) func_088D87AC(e, v);
        s->u.pc += 2;
        break;
    }
    case 31:
        e = Event_Get();
        if (e) {
            if (!func_088D8AF8(e)) return 0;
            s->u.pc += 1;
        } else {
            s->u.pc += 1;
        }
        break;
    case 32: {
        v = s->u.pc[2];
        e = Event_Get();
        if (e) func_088D8CAC(e, v);
        s->u.pc += 3;
        break;
    }
    case 33: {
        v = s->u.pc[1];
        e = Event_Get();
        if (e) func_088D82AC(e, v);
        s->u.pc += 2;
        break;
    }
    case 34: {
        v = s->u.pc[1];
        e = Event_Get();
        if (e) func_088D8380(e, v);
        s->u.pc += 2;
        break;
    }
    case 35:
        e = Event_Get();
        if (e) func_088D9168(e, 1);
        s->u.pc += 1;
        break;
    case 36: {
        v = s->u.pc[1];
        if (Event_Get()) D_08A27468->Set561(v != 0);
        s->u.pc += 2;
        break;
    }
    case 37: {
        v = s->u.pc[1];
        e = Event_Get();
        if (e) {
            if (v == 0) func_088D9208(e);
            else func_088D9174(e);
        }
        s->u.pc += 2;
        break;
    }
    case 38:
        e = Event_Get();
        if (e) func_088D92B4(e);
        s->u.pc += 1;
        break;
    case 39: {
        int i;
        for (i = 0; i < 4; i++) {
            Node *h = &g_ActorMgr.lists[i].head;
            Node *n;
            for (n = h->next; n != h; n = n->next) {
                if (n->data) n->data->f20 |= 8;
            }
        }
        s->u.pc += 1;
        break;
    }
    }
    return s->u.pc;
}
