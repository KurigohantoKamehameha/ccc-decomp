extern "C" {
extern int g_Event;
void EventRes_Dtor(int param_1, unsigned int param_2);
void EventRes_ReleaseAllPaks(char *param_1);
void Event_Dtor(int param_1, unsigned int param_2);
void EventRes_ReleaseAll(int param_1, char param_2);
void Script_Release(unsigned int *param_1);
void FieldEffect_DeleteEventEffects(void);

void Event_Close(void)

{
    if (g_Event != 0) {
        FieldEffect_DeleteEventEffects();
        EventRes_ReleaseAll(*(unsigned int *)(g_Event + 0x1c0), 0);
        EventRes_ReleaseAllPaks((char *)(*(unsigned int *)(g_Event + 0x1c0)));
        if (*(int *)(g_Event + 0x1c0) != 0) {
            EventRes_Dtor(*(int *)(g_Event + 0x1c0), 3);
            *(unsigned int *)(g_Event + 0x1c0) = 0;
        }
        Script_Release((unsigned int *)(g_Event + 0xe0));
        Event_Dtor(g_Event, 3);
        g_Event = 0;
    }
    return;
}
}
