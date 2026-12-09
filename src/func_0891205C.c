int Sound_PlaySeIndex(int, int, int, int, int, int); void func_08912100(int, int, int, float, float, float, float);
int func_0891205C(int snd, int id, int c, float a, float b, float d, float e){ int h = Sound_PlaySeIndex(snd, id, 0, 0, 0x7F, 0x40); if (h) func_08912100(snd, h, c, a, b, d, e); return h; }
