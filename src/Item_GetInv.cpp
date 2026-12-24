extern "C" {
typedef struct Inv {
    unsigned int flags;
    int count;
} Inv;

typedef struct Save {
    char p[0xC4];
    Inv inv[1];
} Save;

extern Save g_Save;
extern int ItemParam_IndexOf(int, int);

void *Item_GetInv(int kind, int id)
{
    int i = ItemParam_IndexOf(kind, id);
    if (i != -1)
        return &g_Save.inv[i];
    return 0;
}
}
