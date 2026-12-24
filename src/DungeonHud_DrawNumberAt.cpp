struct Vec4;
extern "C" {
extern int g_DungeonHud;
void DungeonHud_DrawWorldNumber(float param_1, unsigned int param_2, float *param_3, unsigned int param_4,
    unsigned int param_5, int param_6, unsigned int param_7, void *param_8, int param_9);

void DungeonHud_DrawNumberAt(float param_1, Vec4 *param_2, unsigned int param_3, unsigned int param_4, int param_5, unsigned int param_6, void *param_7, int param_8)
{
    if (g_DungeonHud != 0) {
        DungeonHud_DrawWorldNumber(
            param_1, g_DungeonHud, (float *)param_2, param_3, param_4, param_5, param_6, param_7, param_8);
    }
    return;
}
}
