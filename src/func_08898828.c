typedef struct { char p[0x290]; char layout[0xB4]; int f344, left, shown; } S;
extern int D_08A28D24;
extern void Layout_PlayMotion(void *, int, int, int);
void func_08898828(S *s, int n)
{
    if (s->left > 0) {
        int left = s->left - n;
        s->f344 = 0;
        if (left < 0) {
            s->left = 0;
            s->shown = left + n;
        } else {
            s->left = left;
            s->shown = n;
        }
        D_08A28D24 = s->left;
        Layout_PlayMotion(s->layout, 13, 1, 0);
    }
}
