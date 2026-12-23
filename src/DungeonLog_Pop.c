typedef struct Msg {
    char pad[0x170];
    char text[32][0x81];
    char pad1190[0x1190 - 0x170 - 32 * 0x81];
    int name[32];
    int voice[32];
    int kind[32];
    int arg[32];
    int head;
    int f1394;
    int count;
    int curKind;
    int curVoice;
    int f13A4;
    int curName;
    int curArg;
    int histIdx;
    int histCnt;
    int se;
    char hist[2][0x81];
} Msg;
extern char *strcpy(char *, const char *);
extern int func_08805724(void);
extern void DungeonLog_SetCharaFace(Msg *, int, int);
extern int func_08806AF4(int);
int DungeonLog_Pop(Msg *m)
{
    int i;
    if (!m->count)
        return 0;
    i = (m->head - m->count) & 31;
    if (m->kind[i] == -3 && func_08805724())
        return 0;
    if (m->name[i] == -1) {
        strcpy(m->hist[m->histIdx], m->text[i]);
        m->histIdx = (m->histIdx + 1) & 1;
        m->histCnt++;
        m->histCnt = m->histCnt < 4 ? m->histCnt : 3;
    } else {
        m->histIdx = 0;
        m->histCnt = 1;
        strcpy(m->hist[0], m->text[i]);
    }
    m->curName = m->name[i];
    m->curArg = m->voice[i];
    DungeonLog_SetCharaFace(m, m->curName, m->curArg);
    m->curKind = m->kind[i];
    m->curVoice = -1;
    m->se = func_08806AF4(m->arg[i]);
    m->count--;
    return 1;
}
