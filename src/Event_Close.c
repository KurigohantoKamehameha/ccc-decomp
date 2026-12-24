typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined3;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned char byte;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned int uint;
typedef unsigned long ulong;
typedef long long longlong;
typedef unsigned long long ulonglong;
typedef unsigned char bool;
typedef int code();
typedef unsigned short word;
typedef unsigned int dword;
extern int g_Event;
void EventRes_Dtor(int param_1, uint param_2);
void EventRes_ReleaseAllPaks(char *param_1);
void Event_Dtor(int param_1, uint param_2);
void EventRes_ReleaseAll(int param_1, char param_2);
void Script_Release(uint *param_1);
void FieldEffect_DeleteEventEffects(void);

void Event_Close(void)

{
    if (g_Event != 0) {
        FieldEffect_DeleteEventEffects();
        EventRes_ReleaseAll(*(undefined4 *)(g_Event + 0x1c0), 0);
        EventRes_ReleaseAllPaks(*(undefined4 *)(g_Event + 0x1c0));
        if (*(int *)(g_Event + 0x1c0) != 0) {
            EventRes_Dtor(*(int *)(g_Event + 0x1c0), 3);
            *(undefined4 *)(g_Event + 0x1c0) = 0;
        }
        Script_Release(g_Event + 0xe0);
        Event_Dtor(g_Event, 3);
        g_Event = 0;
    }
    return;
}
