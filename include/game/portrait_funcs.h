#ifndef GAME_PORTRAIT_FUNCS_H
#define GAME_PORTRAIT_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void *Portrait_Find(int k);
void *Portrait_FindEvent(int k);
void *Portrait_FindEx(int k);
void Portrait_Free(void *arg0);
void Portrait_FreeEvent(int arg0);
int Portrait_Load(int id, void *data, int n, unsigned char alternate, unsigned char option);
int Portrait_LoadEvent(int id, void *data, int n);
void Portrait_LoadTexture(int p0, int p1, int p2, int p3);
#ifdef __cplusplus
}
#endif

#endif
