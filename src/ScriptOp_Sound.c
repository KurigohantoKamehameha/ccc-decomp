typedef struct Script { char p0[8]; int *pc; char pC[0x44 - 0xC]; char *base; char p48[0x70 - 0x48]; int res; int res2; } Script;
typedef struct { char p[0x20]; int id; char t[0x40 - 0x24]; } Ch;
typedef struct { int f0; Ch ch[8]; } Snd;
extern Snd *g_Sound;
typedef struct { char p[0x44]; int f44; } Save;
extern Save g_Save;
int *Script_ReadOpOperand(Script *s, int *pc, int **a);
int *Script_ReadOpOperands2(Script *s, int *pc, int **a, int **b);
int *Script_ReadOperand(Script *s, int *pc, int **a);
int Sound_PlayVoice(Snd *, int, int, unsigned char, int, int);
int Sound_PlaySe(Snd *, int, int, int, unsigned char, int, int, int);
int Sound_PlaySeIndex(Snd *, int, unsigned char, int, int, int);
int Sound_LoadBank(Snd *, int);
int Sound_FreeBank(Snd *, int);
void func_08912D88(Snd *, int, int);
void Sound_StopVoice(Snd *, int, int);
int func_08912D28(Snd *, int);
void func_08912388(Snd *, int, int);
int func_08911384(int);
void func_08912F08(Snd *);
int func_08912F38(Snd *);
void func_08912C04(Snd *, int, int, int);
int func_088160E0(int);
void Sound_StopStream(Snd *);
void func_08911F14(Snd *, int, int, unsigned char, int, int, int);
void func_08912428(Snd *, int, int, int);
int func_08806AF4(int);
int Pak_PendingCount(void);
inline void PlayVoice(Snd *g, int id, int ch, unsigned char z, int x, int y) { Sound_PlayVoice(g, id, ch, z, x, y); }
int *ScriptOp_Sound(Script *s)
{
    int *a;
    int *b;
    int *c;
    int *d;
    int r;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0: {
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        s->pc = Script_ReadOperand(s, s->pc, &d);
        int ch = *a; Ch *arr = g_Sound->ch;
        if (arr[ch].id != *b) { PlayVoice(g_Sound, *b, ch, 0, *c, *d); } else { int v = *d; func_08912D88(g_Sound, *b, v); }
        break;
    }
    case 1: {
        int x, y;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        x = *a;
        y = *b;
        Sound_StopVoice(g_Sound, x, y);
        break;
    }
    case 4: {
        int x;
        int *pc = Script_ReadOpOperand(s, s->pc, &a);
        x = *a;
        if (func_08912D28(g_Sound, x) == 1) return 0;
        s->pc = pc;
        break;
    }
    case 5: {
        int x;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        x = *a;
        r = func_08912D28(g_Sound, x);
        s->res = r;
        s->res2 = r;
        break;
    }
    case 6: {
        int x, y, z;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        x = *a;
        y = *b;
        z = *c;
        { unsigned char q = 0; Sound_PlayVoice(g_Sound, x, 1, q, y, z); }
        break;
    }
    case 7: {
        int x, y, z;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        x = *a;
        y = *b;
        z = *c;
        { unsigned char q = 0; Sound_PlayVoice(g_Sound, x, 0, q, y, z); }
        break;
    }
    case 20: {
        int x;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        x = *a;
        r = Sound_LoadBank(g_Sound, x);
        s->res = r;
        s->res2 = r;
        break;
    }
    case 21: {
        int x;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        x = *a;
        r = Sound_FreeBank(g_Sound, x);
        s->res = r;
        s->res2 = r;
        break;
    }
    case 22: {
        int x, y;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        x = *a;
        y = *b;
        { unsigned char q = 0; r = Sound_PlaySe(g_Sound, x, 0, y, q, 0, 0x7F, 0x40); }
        s->res = r;
        s->res2 = r;
        break;
    }
    case 23: {
        int x;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        x = *a;
        func_08912388(g_Sound, x, 0);
        break;
    }
    case 24: {
        int x, y, w;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        x = *a;
        y = *b;
        w = *s->pc;
        { unsigned char q = 0; r = Sound_PlaySe(g_Sound, x, 0, y, q, w, 0x7F, 0x40); }
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    }
    case 25: {
        int x, y;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        x = *a;
        y = *b;
        func_08912388(g_Sound, x, y);
        break;
    }
    case 26: {
        int x;
        int *pc = Script_ReadOpOperand(s, s->pc, &a);
        x = *a;
        if (func_08911384(x) == 1) return 0;
        s->pc = pc;
        break;
    }
    case 27: {
        int x;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        x = *a;
        { unsigned char q = 0; r = Sound_PlaySeIndex(g_Sound, x, q, 0, 0x7F, 0x40); }
        s->res = r;
        s->res2 = r;
        break;
    }
    case 30:
        if (g_Sound) func_08912F08(g_Sound);
        s->pc += 1;
        break;
    case 31:
        func_08912F38(g_Sound);
        s->pc += 1;
        break;
    case 32: {
        int x, y;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        x = *a;
        y = *b;
        func_08912D88(g_Sound, x, y);
        break;
    }
    case 33: {
        int x, y, z;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        x = *a;
        y = *b;
        z = *c;
        func_08912C04(g_Sound, x, y, z);
        break;
    }
    case 34: {
        int x, y;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        x = *a;
        y = *b;
        { unsigned char q = 0; r = Sound_PlaySeIndex(g_Sound, x, q, y, 0x7F, 0x40); }
        s->res = r;
        s->res2 = r;
        break;
    }
    case 35:
        if (g_Save.f44 != 0) {
            int off = s->pc[1];
            int v = *(int *)(s->base + off);
            if (v != -1) {
                int id;
                if (Pak_PendingCount()) return 0;
                id = func_08806AF4(v);
                { unsigned char q = 0; Sound_PlayVoice(g_Sound, id, 1, q, 0, 0x7F); }
            }
        }
        s->pc += 2;
        break;
    case 36: {
        int one = 1;
        if (func_088160E0(one) == 1) return 0;
        s->pc += 1;
        break;
    }
    case 37:
        Sound_StopStream(g_Sound);
        s->pc += 1;
        break;
    case 38: {
        int x, y;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        x = *a;
        y = *b;
        { unsigned char q = 0; func_08911F14(g_Sound, x, y, q, 0, 0x7F, 0x40); }
        break;
    }
    case 39: {
        int *e;
        int x, y, z;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &e);
        x = *a;
        y = *b;
        z = *e;
        func_08912428(g_Sound, x, y, z);
        break;
    }
    case 40: {
        int *f;
        int *g;
        int *h;
        int x, y, z;
        s->pc = Script_ReadOpOperands2(s, s->pc, &f, &g);
        s->pc = Script_ReadOperand(s, s->pc, &h);
        x = *f;
        z = *h;
        y = *g;
        { unsigned char q = 0; r = Sound_PlaySeIndex(g_Sound, x, q, z, y, 0x40); }
        s->res = r;
        s->res2 = r;
        break;
    }
    case 41:
        Sound_StopStream(g_Sound);
        s->pc += 1;
        break;
    }
    return s->pc;
}
