extern "C" {
void *BgField_Get(void);
int BgField_IsDungeon(void *);
void DungeonHud_Disable(void);
void *TimeIcon_Get(void);
void TimeIcon_HideNow(void *);
void TimeIcon_Hide(void *);

void FieldUi_Disable(unsigned char flag)
{
    void *bg = BgField_Get();
    if (bg) {
        if (BgField_IsDungeon(bg)) {
            DungeonHud_Disable();
        } else {
            void *x = TimeIcon_Get();
            if (x) {
                if (flag)
                    TimeIcon_HideNow(x);
                else
                    TimeIcon_Hide(x);
            }
        }
    }
}
}
