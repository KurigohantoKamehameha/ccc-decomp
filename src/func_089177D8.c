typedef struct Movie { char p0[8]; int *frames; char pC[0xC]; int cur; int p1C; int count; char p24[0x18]; int vblank; } Movie;
int func_089175F4(Movie *);
void Movie_ConvertFrame(Movie *, int);
void func_08996750(int, int);
int func_08916F8C(int);
void func_088E2CD4(void);
int func_089177D8(Movie *m)
{
    if (func_089175F4(m) == 1 || func_089175F4(m) == 0xFF) {
        Movie_ConvertFrame(m, m->frames[m->cur]);
        func_08996750(0, 0);
        m->cur = (m->cur + 1) % m->count;
        func_08916F8C(m->vblank);
        func_088E2CD4();
    } else {
        m->cur = (m->cur + 1) % m->count;
    }
    return 0;
}
