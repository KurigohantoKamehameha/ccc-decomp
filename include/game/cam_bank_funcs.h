#ifndef GAME_CAM_BANK_FUNCS_H
#define GAME_CAM_BANK_FUNCS_H

struct CamBank;

extern "C" {
void CamBank_Delete(CamBank *camBank);
void *CamBank_Find(CamBank *camBank, int key);
void *CamBank_Load(int p0);
void CamBank_Relocate(CamBank *camBank);
}

#endif
