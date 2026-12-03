typedef struct Grp { char d[0x1C10]; } Grp;
typedef struct Mgr { char pad[0x910]; Grp g[4]; } Mgr;
extern Mgr g_ActorMgr;
int func_088E41F0(Grp *);
int func_088215DC(int idx)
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
        sum += func_088E41F0(&g_ActorMgr.g[i]);
    return sum;
}
