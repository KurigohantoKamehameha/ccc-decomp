typedef struct { short id; char pad[0x16]; } First;
typedef struct { short id; char pad[0x6A]; } Servant;
typedef struct { short id; char pad[0x56]; } Other;
typedef struct { char pad[0xCC6]; short option; } Save;
extern Save g_Save;
extern int CharaId_Kind(int);
extern int func_08823C58(First *, int);
extern void func_08826A40(Servant *);
extern int ServantParam_Copy(Servant *, int, int);
extern int func_08823D18(Other *,int,int);
int func_08823E1C(int id)
{
    First first;
    Servant servant;
    Other other;
    int result = -1;
    switch (CharaId_Kind(id)) {
    case 0:
        if (func_08823C58(&first, id))
            result = first.id;
        break;
    case 1:
        func_08826A40(&servant);
        if (ServantParam_Copy(&servant, id, g_Save.option))
            result = servant.id;
        break;
    case 2:
        if (func_08823D18(&other, id, 1))
            result = other.id;
        break;
    }
    return result;
}
