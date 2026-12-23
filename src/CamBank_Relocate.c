typedef struct It { int key; int val; } It;
typedef struct S { void *f0; It *f4; int f8; } S;
int PackFile_GetData(void *, int);
void CamAnim_Relocate(int);
const char *PackFile_GetName(void *, int);
int atoi(const char *);
void CamBank_Relocate(S *s)
{
    int i;
    if (s == 0) return;
    for (i = 0; i < s->f8; i++) {
        s->f4[i].key = PackFile_GetData(s->f0, i);
        if (s->f4[i].key) {
            CamAnim_Relocate(s->f4[i].key);
            s->f4[i].val = atoi(PackFile_GetName(s->f0, i));
        }
    }
}
