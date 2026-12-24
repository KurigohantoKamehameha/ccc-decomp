struct Mat { int m[16]; };
struct Sub { int f0, id; };
struct Obj { char p00[0x14]; int kind; char p18[0x458]; Sub *sub; char p474[0x9C]; float scale; char p514[0x11C]; char motion[0xD0]; Mat a, b, c; char p7C0[0x10C]; void *lookPose;
    Mat A() const { return a; } Mat B() const { return b; } Mat C() const { return c; }
    void GetA(Mat &o) const { Mat t = a; o = t; } void GetB(Mat &o) const { Mat t = b; o = t; } void GetC(Mat &o) const { Mat t = c; o = t; }
    int T1() const { if (scale != 1.0f) return 1; return 0; } bool T2() const { if (scale != 1.0f) return true; return false; } int T3() const { if (scale != 1.0f) return 1; else return 0; } int S1() const { if (scale == 1.0f) return 0; return 1; } bool S2() const { return scale != 1.0f; } int Scaled() const { return scale == 1.0f ? 0 : 1; } };
extern "C" {
void LookAt_UseBoneMatrix(void *);
void LookAt_UseActorMatrix(void *);
void LookPose_Update(void *, Mat *, Mat *, Mat *, int, int);
void Actor_UpdateLookPose(Obj *o, bool on)
{
    int id = -1;
    if (o->sub)
        id = o->sub->id;
    int go = 0;
    if (on)
        go = 1;
    else {
        if (!o->T1())
            go = 1;
    }
    if (go) {
        if (o->kind >= 0x9E && o->kind < 0xD0) {
            if (id >= 0xA1 && id < 0xA4)
                LookAt_UseBoneMatrix(o->motion);
            else
                LookAt_UseActorMatrix(o->motion);
        } else
            LookAt_UseActorMatrix(o->motion);
        if (o->lookPose) {
            Mat a, b, c;
            a = o->A();
            b = o->B();
            LookPose_Update(o->lookPose, &a, &b, &(c = o->C()), id, on);
        }
    }
}
}
