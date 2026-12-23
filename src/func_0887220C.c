typedef struct {
    char pad00[0x48];
    int phase;
    char pad4C[4];
    int alpha;
    int frame;
} Fade;

extern void Task_SetEnabled(Fade *, int);

void func_0887220C(Fade *fade)
{
    switch (fade->phase) {
    case 0: {
        int frame = ++fade->frame;
        int opacity = frame * 255 / 6;
        fade->alpha = opacity;
        if (frame >= 6) {
            fade->phase = 1;
        }
        break;
    }
    case 1:
        break;
    case 2: {
        int frame = --fade->frame;
        int opacity = frame * 255 / 6;
        fade->alpha = opacity;
        if (frame <= 0) {
            Task_SetEnabled(fade, 0);
        }
        break;
    }
    }
}
