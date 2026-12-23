struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(float a, float b, float c) : x(a), y(b), z(c) {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" {
void Vfpu_Vec3Sub(V *, const V *, const V *);
void Vfpu_Vec3Add(V *, const V *, const V *);
void Vfpu_Vec3Scale(V *, const V *, float);
}
inline void Copy(V &o, const V &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline V operator-(const V &a, const V &b) { V o; V r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); return o; }
inline V operator+(const V &a, const V &b) { V o; V r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); return o; }
inline V operator*(const V &a, float k) { V o; V r; Vfpu_Vec3Scale(&r, &a, k); Copy(o, r); return o; }
struct Cam { char p00[0x48]; int f48; char p4C[4]; char f50[0x14]; float f64; char p68[8]; V f70, f80; char p90[0x10]; float fA0; char pA4[0x27C]; int kind; char p324[0xC]; V f330, f340; char p350[0x88]; int f3D8; char p3DC[0x104]; V f4E0, f4F0; char p500[0x58]; float f558; void *f55C; unsigned char f560, f561; char p562[0xE]; char f570[0x10]; float f580, f584;
    V At() const { return f330; } V Eye() const { return f340; } void PutAt(V *r) const { r->x = f330.x; r->y = f330.y; r->z = f330.z; } void PutEye(V *r) const { r->x = f340.x; r->y = f340.y; r->z = f340.z; }
    void SetEye(V &t, const V *v) { if (v) t = *v; f340 = t; } void SetAt(V &t, const V *v) { if (v) t = *v; f330 = t; } };
struct GS { int f0; };
extern "C" {
extern GS g_GameState;
extern Cam *g_Camera;
void GameCamera_UpdateFollow(Cam *); void GameCamera_UpdateBattle(Cam *); void GameCamera_UpdateFixed(Cam *); void GameCamera_UpdateMove(Cam *); void GameCamera_UpdateOnPath(Cam *); void GameCamera_UpdateShot(Cam *);
void GameCamera_UpdateOrbit(Cam *); void GameCamera_UpdateKeyMove(Cam *); void GameCamera_UpdateBattleKey(Cam *); void GameCamera_ApplyViewport(Cam *, int); void GameCamera_UpdateShake(Cam *); void GameCamera_StepRoll(Cam *); void GameCamera_StepFov(Cam *); void GameCamera_ApplyToCamera(Cam *);
void CamAnim_Apply(void *, char *, float *, char *, float, unsigned char);
void GameCamera_SetFov(Cam *, float); void GameCamera_SetRoll(Cam *, float);
void GameCamera_Update(Cam *o)
{
    int upd = 0;
    V t, u;V *pt = &t, *pu = &u;
    switch (o->kind) {
    case 1: case 15: if (!g_GameState.f0) GameCamera_UpdateFollow(o); break;
    case 2: GameCamera_UpdateBattle(o); upd = 1; break;
    case 3: if (!g_GameState.f0) GameCamera_UpdateFixed(o); break;
    case 4: if (g_GameState.f0) break; GameCamera_UpdateMove(o); upd = 1;
    case 5: break;
    case 6: case 9: GameCamera_UpdateOnPath(o); break;
    case 7: GameCamera_UpdateShot(o); upd = 1; break;
    case 8: if (!g_GameState.f0) GameCamera_UpdateOrbit(o); break;
    case 11: GameCamera_UpdateKeyMove(o); break;
    case 12: {

        if (o->f55C && !o->f560) {
            o->f558 += o->f584;
            CamAnim_Apply(o->f55C, o->f50, &o->f558, o->f570, o->f580, o->f561);
        }
        g_Camera->SetEye(t, &o->f70);
        g_Camera->SetAt(t, &o->f80);
        GameCamera_SetFov(g_Camera, o->f64);
        GameCamera_SetRoll(g_Camera, o->fA0);
        break;
    }
    case 13: GameCamera_UpdateFollow(o); break;
    case 14: GameCamera_UpdateBattleKey(o); break;
    case 10: GameCamera_ApplyViewport(o, 0); break;
    }
    if (upd) {
        Copy(u, o->f340); o->f4E0 = u;
        o->PutAt(&u); o->f4F0 = u;
    }
    GameCamera_UpdateShake(o);
    GameCamera_StepRoll(o);
    GameCamera_StepFov(o);
    GameCamera_ApplyToCamera(o);
    if (++o->f3D8 >= 4) o->f48 &= ~0x100;
}
}
