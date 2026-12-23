#include "game/funcs.h"
#include "game/protos.h"
typedef struct E { int f0; char p4[0xC]; char m10[0x240 - 0x10]; char m240[0x264 - 0x240]; char m264[8]; char m26C[8]; char m274[0x6C0 - 0x274]; } E;
typedef struct P { E *e; void *f4; char p8[0x74 - 8]; void *f74; int f78; } P;
extern void ColorAnim_Unload(void *);
extern void Model_Unload(void *);
extern void Model_ClearMotions(void *);
extern void Model_Reset(void *);
extern void Motion_Release(void *);
extern void MaterialAnim_Release(void *);
extern void UvAnimData_Release(void *);
extern void Script_Dtor(void *, int);
extern int BgField_GetId(void);
void FieldMap_Release(P *p){ int i; if (p->f74) File_Free(p->f74);
 if (BgField_GetId() == p->f78) { for (i = 0; i < 5; i++) { E *e = &p->e[i]; Model_Unload(e->m10); Model_Reset(e->m10); Model_ClearMotions(e->m10); e->f0 = 0; } if (p->f4) { Script_Dtor(p->f4, 3); p->f4 = 0; } }
 else { for (i = 0; i < 5; i++) { E *e = &p->e[i]; UvAnimData_Release(e->m240); MaterialAnim_Release(e->m274); Motion_Release(e->m26C); ColorAnim_Unload(e->m264); Model_Unload(e->m10); Model_Reset(e->m10); Model_ClearMotions(e->m10); e->f0 = 0; } if (p->f4) { Script_Dtor(p->f4, 3); p->f4 = 0; } FieldMap_ReleasePak(p); } }
