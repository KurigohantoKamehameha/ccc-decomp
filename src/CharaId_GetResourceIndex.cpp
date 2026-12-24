extern "C" {
typedef struct ServantParam
{
    char pad00[0x42];
    short resourceIndex;
    char pad44[0x28];
} ServantParam;

typedef struct EnemyParam
{
    char pad00[0x44];
    short resourceIndex;
    char pad46[0x12];
} EnemyParam;

extern int CharaId_Kind(int);
extern ServantParam *ServantParam_Ctor(ServantParam *);
extern int ServantParam_Copy(ServantParam *, int, int);
extern int EnemyParam_Copy(EnemyParam *, int, int);

int CharaId_GetResourceIndex(int id)
{
    ServantParam servant;
    EnemyParam enemy;
    int result = 0;
    int kind = CharaId_Kind(id);
    switch (kind) {
    case 0:
        break;
    case 1: {
        ServantParam_Ctor(&servant);
        if (ServantParam_Copy(&servant, id, -1))
            result = servant.resourceIndex;
        break;
    }
    case 2: {
        if (EnemyParam_Copy(&enemy, id, 1))
            result = enemy.resourceIndex;
        break;
    }
    }
    return result;
}
}
