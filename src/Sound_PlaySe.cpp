template<class T> inline T Clamp(const T &v, const T &lo, const T &hi) { return v < lo ? lo : (hi < v ? hi : v); }
#ifdef __cplusplus
extern "C" {
#endif
typedef struct { char pad0[0xA4]; int table[0xF1]; char pad468[0x19C61 - 0x468]; unsigned char vol; } SoundMgr;
int func_08911970(int, int, int, int, int, int, int);
int Sound_PlaySe(SoundMgr *s, int id, int a, int b, unsigned char flag, int c, int vol, int pan) {
    if (id < 0 || id >= 0xF1 || s->table[id] == -1) return 0;
    vol = Clamp(vol, 0, 0x7F);
    vol = (int)((float)vol * ((float)s->vol / 10.0f));
    pan = Clamp(pan, 0, 0x7F);
    return func_08911970(s->table[id], a, b, c, vol, pan, flag);
}
#ifdef __cplusplus
}
#endif
