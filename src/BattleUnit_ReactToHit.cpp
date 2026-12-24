struct V { float x, y, z; int w; V() {} V(float a, float b, float c) : x(a), y(b), z(c) {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} } __attribute__((aligned(16)));
struct A { int f0, f4, f8, fC, f10, f14, f18; V v; unsigned char b30, b31; A() { f18 = -1; f14 = -1; f0 = -1; f4 = 0; v = V(0.0f, 0.0f, 0.0f); b30 = 1; b31 = 0; f8 = 0x5E; fC = 7; f10 = 0x1007000; } };
extern "C" void BattleUnit_StartHitEffect(int, A); extern "C" void BattleUnit_PlayActionVoice(int, int);
extern "C" void BattleUnit_ReactToHit(int state)
{
    A a;
    BattleUnit_StartHitEffect(state, a);
    BattleUnit_PlayActionVoice(state, 6);
}
