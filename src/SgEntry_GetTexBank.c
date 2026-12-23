typedef struct {
    unsigned int type;
    int index;
} Entry;
int SgEntry_GetTexBank(Entry *entry)
{
    int index = entry->index;
    unsigned int resourceId = -1;

    if (index >= 0 && index < 4) {
        switch (entry->type) {
        case 0:
            resourceId = 0x28A;
            break;
        case 1:
            resourceId = 0x286;
            break;
        case 2:
            resourceId = 0x282;
            break;
        case 3:
            resourceId = 0x28E;
            break;
        case 4:
            resourceId = 0x276;
            break;
        case 5:
            resourceId = 0x27E;
            break;
        case 7:
            resourceId = 0x27A;
            break;
        }
        if (resourceId != -1)
            return resourceId + index;
    }
    return resourceId;
}
