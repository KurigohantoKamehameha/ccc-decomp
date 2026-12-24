#include "game/funcs.h"
#include "game/protos.h"
typedef struct {
    void *data;
    unsigned int size;
} AssetBuffer;

typedef struct {
    char pad[0x10];
    int step;
} AssetSequence;

typedef struct StateHandler StateHandler;


typedef struct {
    char pad[0x8EC];
    AssetSequence sequence;
    char pad900[0x1C];
    AssetBuffer buffer;
} Menu;

extern const char s_interface_equip_msg_bin[1];
extern AssetBuffer g_EquipText;
extern const char s_interface_equip_equip_all_00_dat[1];
extern const char s_interface_equip_0000_mob[1];
extern const char s_interface_equip_equip_00_txb[1];
extern const StateHandler Equip_Unload_method;
extern const StateHandler EquipMenu_UpdateMain_method;

void Equip_LoadAssets(Menu *menu)
{
    switch (menu->sequence.step) {
    case 0: {
        g_EquipText.data = 0;
        g_EquipText.size = 0;
        if (!LayoutRes_Load(s_interface_equip_equip_all_00_dat, 0x413, 1)) {
            Task_SetState(&menu->sequence, &Equip_Unload_method, 0);
        }
        if (!ResTable_Add(s_interface_equip_0000_mob, 0x413)) {
            Task_SetState(&menu->sequence, &Equip_Unload_method, 0);
        }
        if (!TexBank_Load(s_interface_equip_equip_00_txb, 0x132, 0)) {
            Task_SetState(&menu->sequence, &Equip_Unload_method, 0);
        }
        if (!FileRef_Load(s_interface_equip_msg_bin, &g_EquipText.data, &g_EquipText.size)) {
            Task_SetState(&menu->sequence, &Equip_Unload_method, 0);
        }
        Task_SetPhase(&menu->sequence, 1);
        break;
    }
    case 1: {
        FileRef_Set(&menu->buffer, g_EquipText.data, g_EquipText.size);
        Task_SetState(&menu->sequence, &EquipMenu_UpdateMain_method, 0);
        break;
    }
    }
}
