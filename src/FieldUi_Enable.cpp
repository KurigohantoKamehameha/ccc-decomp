extern "C" {
void *BgField_Get(void);
int BgField_IsDungeon(void *);
void DungeonHud_Enable(void);
void *TimeIcon_Get(void);
void TimeIcon_Show(void *);

void FieldUi_Enable(void)
{
    void *bg = BgField_Get();
    if (bg) {
        if (BgField_IsDungeon(bg)) {
            DungeonHud_Enable();
        } else {
            void *x = TimeIcon_Get();
            if (x)
                TimeIcon_Show(x);
        }
    }
}
}
