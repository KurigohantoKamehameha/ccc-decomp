struct Tb { int n; void *data; };
extern struct Tb *g_ItemTable, *g_EquipTable; extern char D_089A78A4[1], D_089A78BC[1];
struct Tb *File_Load(char *, int, int, int, int, int);
void ItemParam_Load(void){ char *names[2]; names[0] = D_089A78A4; names[1] = D_089A78BC; g_ItemTable = File_Load(names[0], 0, 0, -1, 0, 0); if (g_ItemTable) g_ItemTable->data = (char *)g_ItemTable + 8; g_EquipTable = File_Load(names[1], 0, 0, -1, 0, 0); if (g_EquipTable) g_EquipTable->data = (char *)g_EquipTable + 8; }
