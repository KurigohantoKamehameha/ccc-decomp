struct E8 {
    int a;
    int b;
};

struct G {
    char pad[0xC8];
    E8 e[16];
};

extern "C" G g_Save;
extern "C" int ItemParam_IndexOf(void);

extern "C" int Inventory_GetFreeSpace(int arg0, int arg1)
{
    int i = ItemParam_IndexOf();
    if (i != -1)
        return 0x63 - g_Save.e[i].a;
    return 0;
}
