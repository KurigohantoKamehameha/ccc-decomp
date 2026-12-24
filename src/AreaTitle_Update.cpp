#include "game/layout.h"
#include "game/area_title.h"
#ifdef __cplusplus
extern "C" {
#endif

extern const char D_089BBF88[1], D_089BBF98[1], D_089BBFAC[1], D_089BBFCC[1];
int sprintf(char *, const char *, ...);
int LayoutRes_Load(const char *, int, int);
int ResTable_Add(const char *, int);
int TexBank_Load(const char *, int, int);
void Layout_Update(Layout *);
void Layout_Setup(Layout *, int, int, int, int, int);
void Layout_PlayMotion(Layout *, int, int, int);
int Layout_IsMotionStop(Layout *);
void AreaTitle_Close(void);

void AreaTitle_Update(AreaTitle *areaTitle)
{
    switch (areaTitle->state) {
    case 0:
        sprintf(areaTitle->name, D_089BBF88, D_089BBF98, areaTitle->index + 1);
        if (!LayoutRes_Load(D_089BBFAC, 0x3C, 1) || !ResTable_Add(D_089BBFCC, 0x15) ||
            !TexBank_Load(areaTitle->name, 0x115, 0)) {
            areaTitle->state = 2;
            break;
        }
        Layout_Setup(&areaTitle->layout, 0x3C, 0x15, 0x115, 1, 1);
        Layout_PlayMotion(&areaTitle->layout, 0, 1, 0);
        areaTitle->state++;
        break;
    case 1:
        if (Layout_IsMotionStop(&areaTitle->layout))
            areaTitle->state++;
        break;
    case 2:
        AreaTitle_Close();
        return;
    }
    Layout_Update(&areaTitle->layout);
}
#ifdef __cplusplus
}
#endif
