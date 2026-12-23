struct V { char p[0x18]; int f18; char q[0x28 - 0x1C]; unsigned char f28; char r[3]; };
extern struct V *g_SeVoices;
int sceSsVoiceGetStatus(int);
void SeVoice_UpdateFinished(void){ int i; for (i = 0; i < 32; i++) { if (g_SeVoices[i].f28) { int st = sceSsVoiceGetStatus(g_SeVoices[i].f18); if (st < 0 || st == 1) g_SeVoices[i].f28 = 0; } } }
