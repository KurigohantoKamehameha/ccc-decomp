typedef struct {
    char pad[0x2F0];
    char records[12];
    char msg[16];
    int step;
    char gap[0x324 - 0x310];
    int kind;
    char reserved[0x920 - 0x328];
    void *file;
    char gap924[12];
    unsigned char started;
} Screen;

typedef struct { void *data; unsigned int size; } Buffer;
extern Buffer g_OsiokiText;
extern void *g_Sound;
extern char Osioki_Unload_method[1], Osioki_UpdateOpen_method[1], s_interface_osioki_msg_bin[1], s_effect_field_ef_evt_Punish_efp[1];
extern char s_interface_osioki_os_start_dat[1], s_interface_osioki_os_select_dat[1], s_interface_osioki_os_cur_dat[1], s_interface_osioki_os_filter_dat[1], s_interface_osioki_os_hp_all_dat[1];
extern char s_interface_osioki_os_mot_mob[1], s_interface_sg_sg_mot_mob[1], s_interface_osioki_os_select_txb[1];
char *Osioki_MakeDatPath(Screen *, int);
char *Sg_MakeDatPath(Screen *, int);
char *Osioki_MakeTxbPath(Screen *, int);
char *Sg_MakeTxbPath(Screen *, int);
void FileRef_Load(char *, void **, unsigned int *);
void FileRef_Set(void *, void *, unsigned int);
void EffectSystem_AddPack(void *, int, int);
int EffectSystem_IsOpen(void);
void EffectSystem_Open(void);
int LayoutRes_Load(char *path, int id, int mode);
int ResTable_Add(char *path, int id);
int TexBank_Load(char *path, int id, int mode);
int LayoutRes_CenterScripts(int id);
void Sound_LoadBank(void *s, int id);
void Osioki_SetState(void *msg, char *text, int a);
void Osioki_SetPhase(void *msg, int a);
void *File_Load(char *path, int a, unsigned int *size, int b, int c, int d);

void Osioki_LoadAssets(Screen *s)
{
    switch (s->step) {
    case 0:
        g_OsiokiText.data = 0;
        g_OsiokiText.size = 0;
        if (!LayoutRes_Load(s_interface_osioki_os_start_dat, 0x432, 1) ||
            !LayoutRes_Load(s_interface_osioki_os_select_dat, 0x433, 1) ||
            !LayoutRes_Load(s_interface_osioki_os_cur_dat, 0x434, 1) ||
            !LayoutRes_Load(s_interface_osioki_os_filter_dat, 0x435, 1) ||
            !LayoutRes_Load(s_interface_osioki_os_hp_all_dat, 0x437, 1) ||
            !LayoutRes_Load(Osioki_MakeDatPath(s, s->kind), 0x436, 1) ||
            !LayoutRes_Load(Sg_MakeDatPath(s, s->kind), 0x42C, 1) ||
            !ResTable_Add(s_interface_osioki_os_mot_mob, 0x433) ||
            !ResTable_Add(s_interface_sg_sg_mot_mob, 0x42C) ||
            !TexBank_Load(s_interface_osioki_os_select_txb, 0x294, 0) ||
            !TexBank_Load(Osioki_MakeTxbPath(s, s->kind), 0x295, 0) ||
            !TexBank_Load(Sg_MakeTxbPath(s, s->kind), 0x265, 0)) {
            Osioki_SetState(s->msg, Osioki_Unload_method, 0);
            break;
        }
        if (!LayoutRes_CenterScripts(0x432) || !LayoutRes_CenterScripts(0x433) ||
            !LayoutRes_CenterScripts(0x434) || !LayoutRes_CenterScripts(0x435) ||
            !LayoutRes_CenterScripts(0x437) || !LayoutRes_CenterScripts(0x436) ||
            !LayoutRes_CenterScripts(0x42C)) {
            Osioki_SetState(s->msg, Osioki_Unload_method, 0);
            return;
        }
        Osioki_SetPhase(s->msg, 1);
        break;
    case 1:
        FileRef_Load(s_interface_osioki_msg_bin, &g_OsiokiText.data, &g_OsiokiText.size);
        FileRef_Set(s->records, g_OsiokiText.data, g_OsiokiText.size);
        Sound_LoadBank(g_Sound, 14);
        s->file = File_Load(s_effect_field_ef_evt_Punish_efp, 0, 0, -1, 0, 0);
        EffectSystem_AddPack(s->file, 1, 0);
        if (!EffectSystem_IsOpen()) {
            EffectSystem_Open();
            s->started = 1;
        }
        Osioki_SetState(s->msg, Osioki_UpdateOpen_method, 0);
        break;
    }
}
