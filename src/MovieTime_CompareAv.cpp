struct S { void *a; void *b; };
extern "C" {
int MovieAudio_GetCount(void *);
int MovieVideo_GetCount(void *);
int MovieAudio_GetTime(void *, int *);
int MovieVideo_GetTime(void *, int *);
extern int D_08ADFD54;
}
inline int GetRange(int d) {
    int r;
    if (d >= -(D_08ADFD54 * 2) && d <= D_08ADFD54 * 4) r = 1;
    else if (d > D_08ADFD54 * 4) r = 2;
    else r = 4;
    return r;
}
extern "C" int MovieTime_CompareAv(struct S *s) {
    int x, y, r;
    if (!s->b) r = 1;
    else if (!MovieAudio_GetCount(s->b) || !MovieVideo_GetCount(s->a)) r = 1;
    else {
        MovieAudio_GetTime(s->b, &x);
        MovieVideo_GetTime(s->a, &y);
        r = GetRange(x - y);
    }
    return r;
}
