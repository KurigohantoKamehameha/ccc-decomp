#include "game/save.h"
struct __attribute__((aligned(16))) P2 { float x, y; int z, w; };
extern "C" {
extern int D_08A29338;
extern const char D_089B8510[1], D_089B8518[1];
extern P2 D_08B64F60;
int func_088B8838(void *, int);
char *Chunk_Find(void *, int);
void *BgField_Get(void);
int func_0895F77C(void *);
void Layout_SetPartNamed(void *, const char *, int);
void Layout_ShowPartNamed(void *, const char *, int);
int Flag_Get(int);
void Layout_Draw(void *);
P2 func_08998730(const P2 *, float);
void Layout_DrawTextNamed(void *, const char *, const P2 *, const char *, const P2 *, int, unsigned int, unsigned int, unsigned char);
}
inline P2 Mul2(const P2 &a, float k) { return func_08998730(&a, k); }
extern "C" void NextObjective_Draw(char *s)
{
    char *lay = s + 0x50;
    if (!func_088B8838(lay, D_08A29338)) {
        int id = g_Save.f84;
        char *text = Chunk_Find(s + 0xB8, id);
        if (text) {
            void *field = BgField_Get();
            if (field) {
                bool on = true;
                if (!func_0895F77C(field))
                    on = false;
                const char *part = D_089B8510;
                Layout_SetPartNamed(lay, part, -1);
                Layout_ShowPartNamed(lay, part, 0);
                if (on && !Flag_Get(0x44)) {
                    Layout_SetPartNamed(lay, part, 0x1900AC);
                    Layout_ShowPartNamed(lay, part, 1);
                }
            }
            Layout_Draw(lay);
            const char *nm = D_089B8518;
            P2 at = Mul2(*(&D_08B64F60), 0.5f);
            Layout_DrawTextNamed(lay, nm, &D_08B64F60, text, &at, 0, 3, -1, 0);
        }
    }
}
