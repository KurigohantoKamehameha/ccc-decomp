struct __attribute__((aligned(16))) Vec { float x, y, z; Vec() {} void Cp(const Vec &o) { *this = o; } void Set(const Vec &o) { x = o.x; y = o.y; z = o.z; } Vec(float a, float b, float c) { x = a; y = b; z = c; } };
struct Unit { int actor; Unit *foe, *master, *servant; int prop, side, kind, charaId, state; char p[0xC]; Vec pos; void SetP(const Vec &v) { pos = v; } int K() const { return state; } Unit *F4() const { return foe; } };
struct Battle { char p[0xF4]; Unit *side[2]; char q[0x228]; int actionIdx; char r[0xE0]; int actions[1]; int At(int i) { int *t = actions; return t[i]; } Unit *Side(int i) { Unit **t = side; return t[i]; } };
extern "C" {
Battle *Battle_Get(void);
bool BattleUnit_CheckCond(Unit *, int);
void BattleUnit_Update(Unit *);
void BattleUnit_GetForward(Unit *, Vec *);
void Vfpu_Vec3Normalize(Vec *, const Vec *);
void Vec3_RotateY(Vec *, const Vec *, float);
void Vfpu_Vec3Scale(Vec *, const Vec *, float);
void Vfpu_Vec3Add(Vec *, const Vec *, const Vec *);
void Battle_GetBasePositions(Battle *, int, Vec *, Vec *);
}
inline void Norm(Vec &d, const Vec &a) { Vec t; Vfpu_Vec3Normalize(&t, &a); d.x = t.x; d.y = t.y; d.z = t.z; }
inline void Scale(Vec &d, const Vec &a, float k) { Vec t; Vfpu_Vec3Scale(&t, &a, k); d.x = t.x; d.y = t.y; d.z = t.z; }
inline void Add(Vec &d, const Vec &a, const Vec &b) { Vec r, t; const Vec *q = &b; Vfpu_Vec3Add(&t, &a, q); r.x = t.x; r.y = t.y; r.z = t.z; d = r; }
extern "C" int BattleUnit_MoveTo(Unit *unit, int mode, int kind, int id, float x, float y, float z)
{
    Battle *b = Battle_Get();
    if (b) {
        int k = b->At(b->actionIdx);
        if ((k == 0xB || k == 0xC) && ((k == 0xB && unit->side == 0) || (k == 0xC && unit->side == 1)))
            return 0;
    }
    if (!BattleUnit_CheckCond(unit, id))
        return 0;
    if (!b)
        return 0;
    if (mode == 0) {
        if (kind == 0) {
            Vec p(x, y, z);
            unit->pos = p;
            BattleUnit_Update(unit);
        } else if (kind == 2) {
            Vec dir, off, side, n, fwd, pos;
            BattleUnit_GetForward(unit, &dir);
            Norm(fwd, dir);
            Vec *pf = &fwd;
            pos.x = unit->pos.x;
            pos.y = unit->pos.y;
            pos.z = unit->pos.z;
            Vec *pp = &pos, *ps = &side;
            Norm(n, *pf);
            Vec3_RotateY(ps, &n, 1.5707964f);
            Scale(off, *ps, x);
            Add(pos, *pp, off);
            Scale(n, *pf, z);
            Add(pos, *pp, n);
            pos.y += y;
            int kk = unit->K();
            if (kk == 1) {
                Unit *t = unit->master;
                if (t) {
                    t->pos = pos;
                    BattleUnit_Update(t);
                }
            } else if (kk == 2) {
                Unit *t = unit->servant;
                if (t) {
                    t->pos = pos;
                    BattleUnit_Update(t);
                }
            }
        } else if (kind == 1) {
            Vec dir, off, side, n, fwd, pos;
            BattleUnit_GetForward(unit, &dir);
            Norm(fwd, dir);
            Vec *pf = &fwd;
            pos.x = unit->pos.x;
            pos.y = unit->pos.y;
            pos.z = unit->pos.z;
            Vec *pp = &pos, *ps = &side;
            Norm(n, *pf);
            Vec3_RotateY(ps, &n, 1.5707964f);
            Scale(off, *ps, x);
            Add(pos, *pp, off);
            Scale(n, *pf, z);
            Add(pos, *pp, n);
            pos.y += y;
            unit->F4()->pos = pos;
            BattleUnit_Update(unit->foe);
        }
    } else if (mode == 1 || mode == 2) {
        Vec p0, p1;
        Battle_GetBasePositions(b, mode != 1, &p0, &p1);
        Vec *q0 = &p0, *q1 = &p1;
        Unit **sd = b->side;
        sd[0]->pos = *q0;
        sd[1]->pos = *q1;
        BattleUnit_Update(sd[0]);
        BattleUnit_Update(sd[1]);
    }
    return 0;
}
