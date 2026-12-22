struct __attribute__((aligned(16))) Vec { float x, y, z; Vec() {} void Cp(const Vec &o) { *this = o; } void Set(const Vec &o) { x = o.x; y = o.y; z = o.z; } Vec(float a, float b, float c) { x = a; y = b; z = c; } };
struct Unit { int f0; Unit *f4, *f8, *fC; int f10, f14, f18, f1C, f20; char p[0xC]; Vec pos; void SetP(const Vec &v) { pos = v; } int K() const { return f20; } Unit *F4() const { return f4; } };
struct Battle { char p[0xF4]; Unit *side[2]; char q[0x228]; int f324; char r[0xE0]; int f408[1]; int At(int i) { int *t = f408; return t[i]; } Unit *Side(int i) { Unit **t = side; return t[i]; } };
extern "C" {
Battle *Battle_Get(void);
bool func_08866618(Unit *, int);
void func_08845964(Unit *);
void func_0884106C(Unit *, Vec *);
void Vfpu_Vec3Normalize(Vec *, const Vec *);
void func_08919840(Vec *, const Vec *, float);
void Vfpu_Vec3Scale(Vec *, const Vec *, float);
void Vfpu_Vec3Add(Vec *, const Vec *, const Vec *);
void func_0884E400(Battle *, int, Vec *, Vec *);
}
inline void Norm(Vec &d, const Vec &a) { Vec t; Vfpu_Vec3Normalize(&t, &a); d.x = t.x; d.y = t.y; d.z = t.z; }
inline void Scale(Vec &d, const Vec &a, float k) { Vec t; Vfpu_Vec3Scale(&t, &a, k); d.x = t.x; d.y = t.y; d.z = t.z; }
inline void Add(Vec &d, const Vec &a, const Vec &b) { Vec r, t; const Vec *q = &b; Vfpu_Vec3Add(&t, &a, q); r.x = t.x; r.y = t.y; r.z = t.z; d = r; }
extern "C" int func_0886AE1C(Unit *s, int mode, int kind, int id, float x, float y, float z)
{
    Battle *b = Battle_Get();
    if (b) {
        int k = b->At(b->f324);
        if ((k == 0xB || k == 0xC) && ((k == 0xB && s->f14 == 0) || (k == 0xC && s->f14 == 1)))
            return 0;
    }
    if (!func_08866618(s, id))
        return 0;
    if (!b)
        return 0;
    if (mode == 0) {
        if (kind == 0) {
            Vec p(x, y, z);
            s->pos = p;
            func_08845964(s);
        } else if (kind == 2) {
            Vec dir, off, side, n, fwd, pos;
            func_0884106C(s, &dir);
            Norm(fwd, dir);
            Vec *pf = &fwd;
            pos.x = s->pos.x;
            pos.y = s->pos.y;
            pos.z = s->pos.z;
            Vec *pp = &pos, *ps = &side;
            Norm(n, *pf);
            func_08919840(ps, &n, 1.5707964f);
            Scale(off, *ps, x);
            Add(pos, *pp, off);
            Scale(n, *pf, z);
            Add(pos, *pp, n);
            pos.y += y;
            int kk = s->K();
            if (kk == 1) {
                Unit *t = s->f8;
                if (t) {
                    t->pos = pos;
                    func_08845964(t);
                }
            } else if (kk == 2) {
                Unit *t = s->fC;
                if (t) {
                    t->pos = pos;
                    func_08845964(t);
                }
            }
        } else if (kind == 1) {
            Vec dir, off, side, n, fwd, pos;
            func_0884106C(s, &dir);
            Norm(fwd, dir);
            Vec *pf = &fwd;
            pos.x = s->pos.x;
            pos.y = s->pos.y;
            pos.z = s->pos.z;
            Vec *pp = &pos, *ps = &side;
            Norm(n, *pf);
            func_08919840(ps, &n, 1.5707964f);
            Scale(off, *ps, x);
            Add(pos, *pp, off);
            Scale(n, *pf, z);
            Add(pos, *pp, n);
            pos.y += y;
            s->F4()->pos = pos;
            func_08845964(s->f4);
        }
    } else if (mode == 1 || mode == 2) {
        Vec p0, p1;
        func_0884E400(b, mode != 1, &p0, &p1);
        Vec *q0 = &p0, *q1 = &p1;
        Unit **sd = b->side;
        sd[0]->pos = *q0;
        sd[1]->pos = *q1;
        func_08845964(sd[0]);
        func_08845964(sd[1]);
    }
    return 0;
}
