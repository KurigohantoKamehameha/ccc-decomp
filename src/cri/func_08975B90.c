struct Entry { int dir, name, size, extract; long long offset; int id, user, crc; };
struct Info { int dir, name, size, extract; long long offset; int id, user, crc; };
struct Reader { char pad000[0x158]; long long f158; };

int func_08975B90(struct Reader *reader, struct Entry *entry, struct Info *info)
{
    if (entry != 0) {
        info->dir = entry->dir;
        info->name = entry->name;
        info->extract = entry->extract;
        info->size = entry->size;
        info->offset = entry->offset + reader->f158;
        info->id = entry->id;
        info->user = entry->user;
        info->crc = entry->crc;
        return 1;
    }
    info->dir = 0;
    info->name = 0;
    info->extract = 0;
    info->size = 0;
    info->offset = 0;
    info->id = 0;
    info->user = 0;
    info->crc = 0;
    return 0;
}
