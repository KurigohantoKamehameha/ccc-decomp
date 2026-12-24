#include "game/item_param.h"


struct S2 { int f0; };
struct S3 { int f0; };
struct S4 { int f0; };
extern "C" int ChaData_Text2(int);
extern "C" int ChaData_Text3(int);
extern "C" int ChaData_Text4(int);
extern "C" void Equip_GetSkillTexts(EquipParam *equip, S2 *p1, S3 *p2, S4 *p3)
{
    if (equip == 0) {
        return;
    }
    int r0 = ChaData_Text2(equip->skill1);
    p1->f0 = r0;
    int r1 = ChaData_Text3(equip->skill1);
    p2->f0 = r1;
    int r2 = ChaData_Text4(equip->skill1);
    p3->f0 = r2;
}
