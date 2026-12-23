extern "C" int g_Sound; extern "C" int Sound_PlaySeIndex(int, int, int, void *, int, int);
struct S { char pad[0x48]; int *p48; };
extern "C" void TriggerUse_PlaySe(S *s){ if (s->p48[8] == 0x1000) { int a = 0; Sound_PlaySeIndex(g_Sound, 0x1FA, a, 0, 0x7F, 0x40); } }
