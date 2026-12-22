extern "C" {
struct Task { int f0, f4, f8; bool Live() { return f0 && f4 && f8; } };
struct S { char p[0x1BE4]; Task *tasks[8]; };
int func_0880843C(void);
int *BgField_Get(void);
Task *func_089566C4(int, int);
void func_08954C50(Task *, void *);
float func_08954C9C(Task *);
void func_08954C00(Task *);
inline bool Live(Task *t) { return t->f0 && t->f4 && t->f8; }
inline bool Live7(Task *u) { if (!u) return false; return u->f0 && u->f4 && u->f8; }
inline float Time5(Task *t) { float f = 0.0f; Task *u = t; bool r = u->f0 && u->f4 && u->f8; if (r) f = func_08954C9C(t); return f; }
void func_0880BD10(S *s, void *mat)
{
    int id = func_0880843C();
    int area = -1;
    int *bg = BgField_Get();
    if (bg)
        area = *bg;
    if (area != -1 && id != -1) {
        int n = area != 0x3C ? 4 : 8;
        float best = 9999.0f;
        bool done = false;
        int pick = -1;
        for (int i = 0; i < n; i++) {
            Task *t = s->tasks[i];
            if (!t) {
                done = true;
                t = s->tasks[i] = func_089566C4(id, 1);
                if (t)
                    func_08954C50(t, mat);
                break;
            }
            float age = Time5(t);
            if (age <= best) {
                best = age;
                pick = i;
            }
        }
        if (!done) {
            if (Live7(s->tasks[pick]))
                func_08954C00(s->tasks[pick]);
            Task *t = s->tasks[pick] = func_089566C4(id, 1);
            if (t)
                func_08954C50(t, mat);
        }
    }
}
}
