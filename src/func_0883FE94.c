typedef struct {
    char pad00[0x42];
    short resourceIndex;
    char pad44[0x28];
} ServantParam;

typedef struct {
    char pad00[0x44];
    short resourceIndex;
    char pad46[0x12];
} EnemyParam;

extern int CharaId_Kind(int);
extern ServantParam *func_08826A40(ServantParam *);
extern int ServantParam_Copy(ServantParam *, int, int);
extern int func_08823D18(EnemyParam *, int, int);

int func_0883FE94(int id)
{
    ServantParam servant;
    EnemyParam enemy;
    int result = 0;
    int kind = CharaId_Kind(id);
    switch (kind) {
    case 0:
        break;
    case 1: {
        func_08826A40(&servant);
        if (ServantParam_Copy(&servant, id, -1))
            result = servant.resourceIndex;
        break;
    }
    case 2: {
        if (func_08823D18(&enemy, id, 1))
            result = enemy.resourceIndex;
        break;
    }
    }
    return result;
}
