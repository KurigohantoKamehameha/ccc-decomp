#ifndef GAME_CAM_BANK_FUNCS_H
#define GAME_CAM_BANK_FUNCS_H

typedef struct CamBank CamBank;

#ifdef __cplusplus
extern "C" {
#endif
void CamBank_Delete(CamBank *camBank);
void *CamBank_Find(CamBank *camBank, int key);
void *CamBank_Load(int path);
void CamBank_Relocate(CamBank *camBank);
#ifdef __cplusplus
}
#endif

#endif
