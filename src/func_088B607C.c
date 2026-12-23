typedef struct {
    char pad[0x4C];
    int stage;
    int asset;
    int f54;
    int mode;
    char gap[0xC];
    int color;
} State;

extern void Gfx_DrawSprite(float x, float y, float scaleX, float scaleY, float rotation,
                         unsigned int color, void *, void *, int id, void *, int);
extern void BattleHud_FillRect(int color, int, void *, int, float x, float y, float width, float height);

void func_088B607C(State *state)
{
    int stage = state->stage;
    if (stage != 7) {
        int low = stage < 3;
        int mode = state->mode;
        int overlay = 2;

        if (!low && stage < 6) {
            int asset = state->asset;
            int drawMode = mode;
            int id = asset | 0x13A0000;
            int color = state->color;
            unsigned char alpha = color >> 24;
            unsigned int opacity = alpha & 0xFF;
            if (overlay == drawMode) {
                opacity = 255;
            }
            Gfx_DrawSprite(240.0f, 136.0f, 1.0f, 1.0f, 0.0f,
                          (opacity << 24) | 0xFFFFFFu, 0, 0, id, 0, 15);
            mode = state->mode;
        }
        if (mode == overlay) {
            BattleHud_FillRect(state->color, -1, 0, 15, 0.0f, 0.0f, 480.0f, 272.0f);
        }
    }
}
