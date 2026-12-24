#include "game/item_param.h"

struct S2 {
    int text;
};

struct S3 {
    int text;
};

struct S4 {
    int text;
};

extern "C" int ChaData_Text2(int);
extern "C" int ChaData_Text3(int);
extern "C" int ChaData_Text4(int);

extern "C" void Equip_GetSkillTexts(EquipParam *equip, const char **p1, const void *p2, const void *p3)
{
    if (equip == 0) {
        return;
    }
    int r0 = ChaData_Text2(equip->skill1);
    ((S2 *)p1)->text = r0;
    int r1 = ChaData_Text3(equip->skill1);
    ((S3 *)p2)->text = r1;
    int r2 = ChaData_Text4(equip->skill1);
    ((S4 *)p3)->text = r2;
}
