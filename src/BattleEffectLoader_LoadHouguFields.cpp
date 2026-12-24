extern "C" {
typedef struct S
{
    char p[0x3A4];
    int ids[2];
    char x;
    unsigned char done;
} S;

extern int BattleEffect_SetFieldSlot(int);
extern void *BattleEffect_GetField(int);
extern void FieldMap_Load(void *, int, int, int);
extern void FieldMap_RestoreBloom(void *);

void BattleEffectLoader_LoadHouguFields(void *s)
{
    if (!((S *)s)->done) {
        unsigned int i;
        void *p;
        for (i = 0; i < 2; i++) {
            int id = ((S *)s)->ids[i];
            if (id >= 0) {
                if (id == 0xAA || id == 0xAB || id == 0xAC || id == 0xAD || id == 0xAE || id == 0xAF) {
                    BattleEffect_SetFieldSlot(i + 1);
                    p = BattleEffect_GetField(i + 1);
                    if (p)
                        FieldMap_Load(p, ((S *)s)->ids[i], 0, 0);
                }
            }
        }
        BattleEffect_SetFieldSlot(0);
        p = BattleEffect_GetField(0);
        if (p)
            FieldMap_RestoreBloom(p);
        ((S *)s)->done = 1;
    }
}
}
