#ifndef GAME_FIELD_DIRECTORY_FUNCS_H
#define GAME_FIELD_DIRECTORY_FUNCS_H

struct FieldDirectory;

extern "C" {
FieldDirectory *FieldDirectory_Ctor(FieldDirectory *dir);
void FieldDirectory_Dtor(FieldDirectory *fieldDirectory, int flag);
bool FieldDirectory_Find(int id, FieldDirectory *out);
}

#endif
