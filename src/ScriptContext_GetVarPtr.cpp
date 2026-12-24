struct ScriptContext {
    int persistent;
    char *save, *state, *actor, *f10, *f14, *object;
};

extern "C" {
extern ScriptContext g_ScriptContext;
void *Field_GetInfo(void);
void *ScriptContext_GetVarPtrStub(void);
void *ScreenFx_GetBarModePtr(void);
void *ScreenFx_GetScriptVar14Ptr(void);
void *ScreenFx_GetScriptVar15Ptr(void);
}

extern "C" void *ScriptContext_GetVarPtr(void *self, int type, int index)
{
    char *p;
    switch (type) {
    case 2:
        return 0;
    case 3:
        switch (index) {
        case 0:
            return g_ScriptContext.save + 0x8;
        case 1:
            return g_ScriptContext.save + 0x24;
        case 2:
            return g_ScriptContext.save + 0x2c;
        case 3:
            return g_ScriptContext.save + 0x60;
        case 4:
            return g_ScriptContext.save + 0x64;
        case 5:
            return g_ScriptContext.save + 0x68;
        case 6:
            return g_ScriptContext.save + 0x6c;
        case 7:
            return g_ScriptContext.save + 0x74;
        case 8:
            return g_ScriptContext.save + 0x7c;
        case 9:
            return g_ScriptContext.save + 0x80;
        case 10:
            return g_ScriptContext.save + 0x28;
        case 11:
            return g_ScriptContext.save + 0xc;
        case 12:
            return g_ScriptContext.save + 0x38;
        }
        return 0;
    case 8:
        switch (index) {
        case 0:
            return g_ScriptContext.state + 0x0;
        case 1:
            return g_ScriptContext.state + 0x4;
        case 2:
            return g_ScriptContext.state + 0x8;
        case 3:
            return g_ScriptContext.state + 0xc;
        case 4:
            return g_ScriptContext.state + 0x10;
        case 5:
            return g_ScriptContext.state + 0x1c;
        case 6:
            return g_ScriptContext.state + 0x20;
        case 7:
            return g_ScriptContext.state + 0x34;
        case 8:
            return g_ScriptContext.state + 0x38;
        case 9:
            return g_ScriptContext.state + 0x3c;
        case 10:
            return g_ScriptContext.state + 0x40;
        }
        return 0;
    case 5:
    case 6:
    case 7:
        if (type == 5)
            p = g_ScriptContext.actor;
        else if (type == 6)
            p = g_ScriptContext.f10;
        else
            p = g_ScriptContext.f14;
        switch (index) {
        case 0:
            return p + 0x1c;
        case 1:
            return p + 0x3c;
        case 2:
            return p + 0x40;
        case 3:
            return p + 0x44;
        case 4:
            return p + 0x48;
        case 5:
            return p + 0x4c;
        case 6:
            return p + 0x50;
        case 7:
            return p + 0x54;
        case 8:
            return p + 0x58;
        case 9:
            return p + 0x5c;
        case 10:
            return p + 0x60;
        case 11:
            return p + 0xcc;
        case 12:
            return p + 0xd0;
        case 100:
            return p + 0x240;
        case 101:
            return p + 0x244;
        case 102:
            return p + 0x248;
        case 200:
            return p + 0x344;
        case 201:
            return p + 0x34C;
        case 202:
            return p + 0x340;
        }
        return 0;
    case 9:
        switch (index) {
        case 0:
            return g_ScriptContext.object + 0xe0;
        case 1:
            return g_ScriptContext.object + 0xe4;
        case 2:
            return g_ScriptContext.object + 0xe8;
        case 3:
            return g_ScriptContext.object + 0xec;
        case 4:
            return g_ScriptContext.object + 0x168;
        case 5:
            return g_ScriptContext.object + 0x1a4;
        case 6:
            return g_ScriptContext.object + 0xf0;
        }
        return 0;
    case 10:
        switch (index) {
        case 0:
            return Field_GetInfo();
        case 1:
            return 0;
        case 2:
            return 0;
        case 3:
            return 0;
        case 4:
            return 0;
        case 5:
            return 0;
        case 6:
            return 0;
        case 7:
            return 0;
        case 8:
            return 0;
        case 9:
            return 0;
        case 10:
            return 0;
        case 11:
            return 0;
        case 12:
            return ScriptContext_GetVarPtrStub();
        case 13:
            return ScreenFx_GetBarModePtr();
        case 14:
            return ScreenFx_GetScriptVar14Ptr();
        case 15:
            return ScreenFx_GetScriptVar15Ptr();
        }
        return 0;
    }
    return 0;
}
