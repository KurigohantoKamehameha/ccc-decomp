#include "game/funcs.h"

int Text_MeasureExpanded(unsigned char *src, int maxLine)
{
    unsigned char *pbVar1;
    int iVar2;
    int local_20;

    if (src == (unsigned char *)0x0) {
        return 0;
    }
    local_20 = Text_Parse((char *)src, -1, 0xffffffff, -1, -1, (int *)0x0, (int *)0x0, 0, (int *)0x0, &local_20, 10);
    pbVar1 = TextBuf_Reserve(local_20 + 1);
    pbVar1 = Text_Expand(src, pbVar1, local_20 + 1);
    iVar2 =
        Text_Parse((char *)pbVar1, -1, 0xffffffff, -1, maxLine, (int *)0x0, (int *)0x0, 0, (int *)0x0, (int *)0x0, 10);
    return iVar2;
}
