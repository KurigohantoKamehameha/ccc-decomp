typedef struct Movie { char p0[8]; int *frames; char pC[0xC]; int cur; int p1C; int count; char p24[0x18]; int vblank; } Movie;
int MovieVideo_GetMode(Movie *);
void Movie_ConvertFrame(Movie *, int);
void func_08996750(int, int);
int MovieSync_WaitVblank(int);
void Gfx_SwapBuffers(void);
int MovieVideo_ShowFrame(Movie *m)
{
    if (MovieVideo_GetMode(m) == 1 || MovieVideo_GetMode(m) == 0xFF) {
        Movie_ConvertFrame(m, m->frames[m->cur]);
        func_08996750(0, 0);
        m->cur = (m->cur + 1) % m->count;
        MovieSync_WaitVblank(m->vblank);
        Gfx_SwapBuffers();
    } else {
        m->cur = (m->cur + 1) % m->count;
    }
    return 0;
}
