extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
M2C_UNK __record_needed_destruction(M2C_UNK *, M2C_UNK *);
extern M2C_UNK D_08A293F4;
extern M2C_UNK g_DayEndPos;

void DayEnd_InitGlobal(void)
{
    M2C_UNK *new_var;
    new_var = &g_DayEndPos;
    *((s32 *)(((s8 *)(&g_DayEndPos)) - -0)) = 0;
    *((s32 *)(((s8 *)new_var) + 4)) = 0;
    __record_needed_destruction(&D_08A293F4, &g_DayEndPos);
}
}
