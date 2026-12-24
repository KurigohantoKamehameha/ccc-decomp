struct Req;
inline int RF14(Req *);
struct Hit { unsigned char f0; int skill; unsigned char f8; int fC, f10, f14; float f18, f1C, f20; unsigned char f24; float f28; int f2C, f30;
    void Set(Req *r, int) { f14 = RF14(r) ? 2 : 0; }
    void Fill(Req *r);
    Hit() { f0 = 0; skill = 0; f8 = 0; f10 = 0; fC = 0; f14 = 0; f20 = 0.0f; f1C = 0.0f; f18 = 0.0f; f2C = 0; f24 = 1; f28 = -1.0f; f30 = 0; } };
struct Req { unsigned char f0; int skill; unsigned char f8; int fC, f10, f14; char p18[8]; float f20, f24, f28; int f2C_; float f30; int f34, f38; };
inline int RF14(Req *r) { return r->f14; }
extern "C" { int SkillData_Get0E(int); int SkillData_Get10(int); void *Chara_GetParamId(void *); int EnemyId_IsSkill21Target(void *); int Damage_CalcPhysical(void *, void *, Hit *); void Chara_AddHp(void *, int); void Chara_AddMp(void *, int); int Damage_CalcMagic(void *, void *, Req *, bool); int Chara_GetLuck(void *); int Chara_GetHp(void *); int Chara_GetMp(void *); int Chara_GetMaxHp(void *); void Chara_SetHp(void *, int); int rand(void); }
struct Rng { int pad[2]; unsigned int s; int e[2]; unsigned short next(unsigned int v) { s = v * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
inline int AtLeast(const int &a, const int &b) { return a < b ? b : a; }
inline int ClampR(const int &v, const int &lo, const int &hi) { return v < lo ? lo : (hi < v ? hi : v); }
inline void Hit::Fill(Req *r) { f14 = r->f14 ? 2 : 0; f0 = r->f0; f24 = 0; f18 = r->f20; f1C = r->f24; f20 = r->f28; f28 = r->f30; f2C = r->f34; skill = SkillData_Get10(r->skill); }
inline void Set(Hit &h, int v, Req *r, int t, void *c) { h.skill = v; h.f14 = r->f14 ? 2 : 0; h.f0 = r->f0; h.f24 = 0; h.f18 = r->f20; h.f1C = r->f24; h.f20 = r->f28; h.f28 = r->f30; h.f2C = r->f34;
 if (t == 0x21) h.f24 = (unsigned char)EnemyId_IsSkill21Target(Chara_GetParamId(c));
 }
extern "C" int Skill_Apply(void *self, void *actor, Req *zzr, int *type)
{
    int ret = 0;
    int d;
    int t = SkillData_Get0E(zzr->skill);
    *type = t;
    switch (t)
    {
    case 13:
    case 15:
    case 16:
    case 30:
    case 32:
    case 33:
    case 37:
        {
            int want = 0x21; Hit h; int *tp = type; h.skill = SkillData_Get10(zzr->skill); int fl = zzr->f14; unsigned char f0 = zzr->f0; int kind = *tp; int md = 0; if (fl) md = 2; h.f14 = md; h.f0 = zzr->f0; h.f24 = 0; h.f18 = zzr->f20; h.f1C = zzr->f24; h.f20 = zzr->f28; h.f28 = zzr->f30; h.f2C = zzr->f34;
if (kind == want)
            {
                h.f24 = (unsigned char)EnemyId_IsSkill21Target(Chara_GetParamId(actor));
                if (h.f24 == 1)
                {
                    h.f30 = 100;
                    zzr->f8 = 1;
                }
            }
            int v = Damage_CalcPhysical(self, actor, &h);
            int a = h.fC, b = h.f10;
            zzr->fC = a;
            zzr->f10 = b;
            ret = v;
            if (h.f0)
            {
                a = 0;
                b = 0;
            }
            Chara_AddHp(actor, -a);
            Chara_AddMp(actor, -b);
            break;
        }
    case 14:
    case 18:
    case 19:
    case 31:
    case 39:
        {
            bool mp = false;
            ret = Damage_CalcMagic(self, actor, zzr, mp);
        }
        break;
    case 17:
        ret = Damage_CalcMagic(self, actor, zzr, 0);
        break;
    case 20:
        {
            float atk = (float)(zzr->f38 * SkillData_Get10(zzr->skill)) / 100.0f;
            float eva = -*(float *)&zzr->f2C_;
            int lo = ClampR((int)(256.0f - (float)Chara_GetLuck(actor) * 0.5f + eva), 0, 256);
            int span = 257 - lo;
            Rng g;
            int n = ClampR(lo + g.next(rand()) % span, 0, 256);
            int q = AtLeast((int)(atk * n * 0.00390625f * ((256 - zzr->f34) * 0.00390625f)), 0); zzr->fC = q; d = zzr->fC; ret = q > 0; if (zzr->f0)
                d = 0;
            Chara_AddHp(actor, -d);
            break;
        }
    case 21:
    case 35:
        {
            float zero = 0.0f;
            int k = 0x23;
            float hund = 100.0f;
            float x = (float)(Chara_GetHp(actor) * SkillData_Get10(zzr->skill)) / hund;
            float y = zero;
            if (*type == k)
                y = (float)(Chara_GetMp(actor) * SkillData_Get10(zzr->skill)) / hund;
            float z = (256 - zzr->f34) * 0.00390625f;
            int a = AtLeast((int)(x * z), 0);
            int b = AtLeast((int)(y * z), 0); int hit = a > 0;
            zzr->fC = a;
            zzr->f10 = b;
            d = b;
ret = *type == k ? (a > 0) | (b > 0) : (a > 0);
            if (zzr->f0)
            {
                a = 0;
                d = 0;
            }
            Chara_AddHp(actor, -a);
            if (*type == k)
                Chara_AddMp(actor, -d);
            break;
        }
    case 22:
    case 38:
        {
            float x = (float)(Chara_GetMaxHp(actor) * SkillData_Get10(zzr->skill)) / 100.0f;
            float z = (256 - zzr->f34) * 0.00390625f;
            float k = zzr->f14 ? 0.5f : 1.0f;
            int a = AtLeast((int)(x * z * k), 0);
            zzr->fC = a;
            d = a; ret = zzr->fC > 0;
            if (zzr->f0)
                d = 0;
            Chara_AddHp(actor, -d);
            break;
        }
    case 23:
        Chara_SetHp(actor, 0);
        break;
    case 24:
        zzr->fC = 99999;
        ret = 1;
        Chara_AddHp(actor, -99999);
        break;
    case 34:
        {
            bool mp = true;
            ret = Damage_CalcMagic(self, actor, zzr, mp);
        }
        break;
    case 36:
        break;
    case 40:
        Chara_SetHp(actor, 0);
        break;
    }
    return ret;
}
