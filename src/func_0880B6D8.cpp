union Color { struct { unsigned char r, g, b, a; }; int v; };
struct Fade {
    int state; Color from, to, cur; int time, length;
    void Step() {
        if (state != 0 && state == 1) {
            int t = time + 1; time = t; if (t < length) { int n = length * t;
                if (n > 0) {
                    float f = n;
                    cur.r = (int)(from.r + (to.r - from.r) / (float)f);
                    cur.g = (int)(from.g + (to.g - from.g) / (float)f);
                    cur.b = (int)(from.b + (to.b - from.b) / (float)f);
                    cur.a = (int)(from.a + (to.a - from.a) / (float)f);
                }
            } else {
                cur.v = to.v;
            }
        }
    }
};
struct Part : Fade { int id; };
struct Actor { char pad00[0x3F0]; char model[0x514]; Part *parts; int count; };
extern "C" {
void func_088FDDBC(void *, int, int);
void func_0880B6D8(Actor *a)
{
    if (a->parts) {
        for (int i = 0; i < a->count; i++) {
            Part *p = &a->parts[i];
            p->Step();
            func_088FDDBC(a->model, p->id, p->cur.a);
        }
    }
}
}
