typedef struct Grp { char d[0x1C10]; } Grp;
typedef struct Mgr { char pad[0x910]; Grp g[4]; } Mgr;
extern Mgr g_ActorMgr;
int DList_Count(Grp *);
int ActorMgr_Count(int idx)
{
    int i, end, sum;
    if (idx == -1) {
        i = 0;
        end = 4;
    } else {
        i = idx;
        end = idx + 1;
    }
    sum = 0;
    for (; i < end; i++)
        sum += DList_Count(&g_ActorMgr.g[i]);
    return sum;
}
