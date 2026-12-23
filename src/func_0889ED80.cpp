struct VG { int group; const int *voices; int Group() const { return group; } const int *Ids() const { return voices; } int Id(int i) const { return voices[i]; } };
extern "C" { extern VG D_089B9904[12]; extern void *g_Sound; int Sg_GetSelectedUnlockedIndex(void *); int func_0889ECB8(void *, int); void Sound_PlayVoice(void *, int, int, int, int, int); }
inline void Pl(int id) { int z = 0; Sound_PlayVoice(g_Sound, id, 1, z, 0, 0x7F); }
extern "C" void func_0889ED80(void *g, int voice)
{
    int group = func_0889ECB8(g, Sg_GetSelectedUnlockedIndex(g)); for (unsigned int i = 0; i < 12; i++) { const VG &e = D_089B9904[i]; if (e.group == group) { const int *ids = e.voices; int v = voice; if (v >= 0 && v <= 10) Pl(ids[v]); break; } }
}
