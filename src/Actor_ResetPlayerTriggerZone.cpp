extern "C" int Actor_FindByKind(int);
extern "C" int Field_IsActive();
extern "C" int FieldTrigger_SetZoneLeaveScript(int);
extern "C" int FieldTrigger_SetZone(int);
extern "C" int Actor_UpdateTriggerZone(int, int);
extern "C" void Actor_ResetPlayerTriggerZone(void)
{
    int r0 = Actor_FindByKind(0);
    if (r0 != 0) {
        int r1 = Field_IsActive();
        if (r1 != 0) {
            FieldTrigger_SetZoneLeaveScript(0);
            FieldTrigger_SetZone(0);
        }
        Actor_UpdateTriggerZone(r0, 1);
    }
}
