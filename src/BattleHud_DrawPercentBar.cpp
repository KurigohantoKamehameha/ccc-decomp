extern "C" {
int func_088549D0(unsigned, int, int, int, int, float, float, float, float, float, float);
void func_08859198(unsigned, int, int, int, float, float, float, float);

void BattleHud_DrawPercentBar(int origin, int y, unsigned color, int texture, int right, int mode,
                   int priority, unsigned overlay, float percent, float change)
{
    int x = origin;
    int height = 5;
    int maxWidth = 86;
    int width = (int)(percent / 100.0f * maxWidth);
    if (right == 1) {
        int shift = maxWidth - width;
        x = (unsigned)x + shift;
    }
    func_088549D0(color, texture, 0, mode, priority, x, y, width, height, 0.0f, 0.0f);
    if (change <= 0.0f) return;
    func_08859198(overlay, -1, 0, priority, (int)((unsigned)x + width), y,
                  (int)(0u - (int)(change / 100.0f * maxWidth)), height);
}
}
