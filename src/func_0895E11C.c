#include "game/field_directory.h"
#include "game/funcs.h"
#include "game/protos.h"
FieldDirectory *func_0895CAFC(FieldDirectory *d);
int func_0895D8AC(int path, FieldDirectory *d);
void func_0895CB48(FieldDirectory *d, int a);

void Field_MakeSubMapPakName(FieldMapPack *o, int path, char *out, int a, int b);
void *memset(void *p, int c, unsigned int n);
void *memcpy(void *d, const void *s, unsigned int n);
void func_0895E11C(FieldMapPack *o, int path, int a, int b)
{
    FieldDirectory d;
    char name[0x80];
    func_0895CAFC(&d);
    if (func_0895D8AC(path, &d) != 0 && d.count > 0) {
        Field_MakeSubMapPakName(o, path, name, a, b);
        Path_StripExt(name, name);
        Pak_Request(name, 0, -1, 0, 0);
        memset(o->pak, 0, 0x40);
        memcpy(o->pak, name, 0x40);
    }
    func_0895CB48(&d, 2);
}
