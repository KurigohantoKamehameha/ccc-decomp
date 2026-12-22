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
struct Actor { char pad00[0x70]; int f70; char pad74[0x74]; Fade fade; char pad100[0x2F0]; int flags; char pad3F4[0x140]; unsigned char alpha; };
extern "C" {
void func_0880B6D8(Actor *);
void func_0880A8AC(Actor *a)
{
    a->fade.Step();
    if (a->fade.state == 1) {
        a->alpha = (int)(a->fade.cur.a / 255.0f * (1.0f - a->f70 / 5.0f) * 255.0f);
        a->flags |= 0x40;
        if (a->fade.time >= a->fade.length)
            a->fade.state = 0;
    }
    func_0880B6D8(a);
}
}
