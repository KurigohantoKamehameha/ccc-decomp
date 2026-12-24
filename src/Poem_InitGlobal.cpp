extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
M2C_UNK __record_needed_destruction(M2C_UNK *, M2C_UNK *);
extern M2C_UNK D_08A2962C;
extern M2C_UNK g_PoemPos;

void Poem_InitGlobal(void)
{
    *((s32 *)(((s8 *)(&g_PoemPos)) + 4)) = (*((s32 *)(((s8 *)(&g_PoemPos)) + 0)) = 0);
    __record_needed_destruction(&D_08A2962C, &g_PoemPos);
}
}
