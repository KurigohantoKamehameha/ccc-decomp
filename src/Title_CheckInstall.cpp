extern "C" {
#include "game/pad.h"
#include "game/title_screen.h"

struct Dlg {
    char p[0x48];
    void *saveDialog;
};

struct Buf {
    int a[4];
};

extern Dlg *g_SystemDialog;
extern void *g_Sound;
extern int g_TitleGameId, g_TitleUserIdKey, g_TitleGameName, D_08A2970C, D_08A29710;
extern char s_GAME_DNS[1];
int Mob_Play(Mob *, int, int, int);
int Se_Play(int);
void InstallEntry_Ctor(Buf *, void *, int);
void InstallEntry_Dtor(Buf *, int);
int InstallTask_Create(int, int, int, int, int, int, int, unsigned short);
void *InstallTask_Get(void);
void InstallTask_Start(void *);
int InstallTask_IsInstalled(void *);
int InstallTask_GetResult(void *);
void Sound_StopVoiceById(void *, int, int);
void SaveDialogTask_Request(void *, int);
int SystemDialog_IsBusy(Dlg *);
void InstallTask_Destroy(void);
int Install_SetMessage(int, unsigned char);
int Dialog_GetError(void);
void Sound_PlayVoice(void *, int, int, int, int, int);

inline bool Hit(int i)
{
    return g_Pad.btn[i].pressed == 0;
}

void Title_CheckInstall(Title *title)
{
    Title *self = title;
    switch (self->installState) {
    case 0:
        Mob_Play(self->mob, -1, 12, 0);
        self->installState = 1;
        break;
    case 1:
        if (self->mob->flags & 2)
            self->installState = 10;
        break;
    case 10:
        if (Hit(10)) {
            Mob_Play(self->mob, -1, 13, 0);
            self->installState = 50;
            Se_Play(5);
        } else if (Hit(9)) {
            Buf b;
            InstallEntry_Ctor(&b, s_GAME_DNS, 1);
            InstallTask_Create(0, 0, g_TitleGameId, g_TitleUserIdKey, g_TitleGameName, D_08A2970C, D_08A29710, 8);
            void *p;
            p = InstallTask_Get();
            if (p)
                InstallTask_Start(p);
            self->installState = 11;
            Sound_StopVoiceById(g_Sound, 0, 30);
            Se_Play(3);
            InstallEntry_Dtor(&b, 2);
        } else if (Hit(11)) {
            SaveDialogTask_Request(g_SystemDialog->saveDialog, 2);
            Se_Play(3);
            self->installState = 80;
        }
        break;
    case 11: {
        void *p = InstallTask_Get();
        if (!p) {
            self->installState = 10;
        } else if (InstallTask_IsInstalled(p)) {
            int r = InstallTask_GetResult(p);
            if (r == 2) {
                self->installState = 30;
            } else {
                self->installState = 40;
                if (r == 1)
                    Se_Play(5);
            }
            if (30 == self->installState || self->installState == 40)
                InstallTask_Destroy();
        }
        break;
    }
    case 30:
        if (Install_SetMessage(4, 0))
            self->installState = 31;
        break;
    case 31:
        if (!Dialog_GetError())
            self->installState = 40;
        break;
    case 40: {
        Mob_Play(self->mob, -1, 13, 0);
        int z = 0;
        Sound_PlayVoice(g_Sound, 0, 0, z, 0, 0x7F);
        self->installState = 50;
        break;
    }
    case 80:
        if (!SystemDialog_IsBusy(g_SystemDialog))
            self->installState = 10;
        break;
    case 50:
        if (self->mob->flags & 2) {
            self->state = 0;
            self->installState = 20;
        }
        break;
    }
}
}
