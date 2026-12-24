#ifdef __cplusplus
extern "C" {
#endif
typedef struct Vtx {
    int color;
    short x, y, z, w;
} Vtx;

extern int D_08A2A400[4][256];
int Random_Next(void);
void *sceGuGetMemory(int);
void sceGuDrawArrayN(int, int, int, int, const void *, const void *);

void EffectScreen_DrawNoise(unsigned char alpha)
{
    int x = 0, y = 0;
    int i, j, k;
    for (x = 0, i = 0; i < 30; i++, x += 16) {
        for (y = 0, j = 0; j < 17; j++, y += 16) {
            int glyph = Random_Next() & 3;
            Vtx *v = (Vtx *)sceGuGetMemory(0xC0);
            int n = 0;
            for (k = 0; k < 256; k++) {
                int c = D_08A2A400[glyph][k];
                if (c) {
                    v[n].color = alpha << 24 | c;
                    v[n].x = x + k % 16;
                    v[n].y = y + k / 16;
                    v[n].z = 0;
                    n++;
                }
            }
            sceGuDrawArrayN(0, 0x80011C, 1, 0x10, 0, v);
        }
    }
}
#ifdef __cplusplus
}
#endif
