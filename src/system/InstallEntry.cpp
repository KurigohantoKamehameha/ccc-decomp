#include "game/addr.h"
#include "game/install_entry_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"

void *InstallEntry_Ctor(void *entry, char *name, unsigned char flag)
{
    unsigned int len;

    memset(entry, 0, 0x10);
    if (name != (char *)0x0) {
        len = strlen(name);
        if ((int)len > 0xc) {
            return entry;
        }
        memcpy(entry, name, 0xc);
    }
    *(unsigned char *)((Addr)entry + 0xd) = flag != '\0';
    return entry;
}

void InstallEntry_Dtor(void *entry, int flag)
{
    if (entry && (flag & 1))
        Mem_Free(entry);
}
