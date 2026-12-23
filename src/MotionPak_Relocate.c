typedef struct It { int key; int val; } It;
typedef struct S { void *f0; It *f4; int f8; } S;
int PackFile_GetData(void *, int);
void Motion_Relocate(It *);
const char *PackFile_GetName(void *, int);
int atoi(const char *);
void MotionPak_Relocate(S *s)
{
    int i;
    if (s == 0) return;
    for (i = 0; i < s->f8; i++) {
        int k = PackFile_GetData(s->f0, i);
        if (k) {
            It *e;
            s->f4[i].key = k;
            Motion_Relocate(&s->f4[i]);
            e = &s->f4[i];
            e->val = atoi(PackFile_GetName(s->f0, i));
        }
    }
}
