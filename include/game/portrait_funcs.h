#ifndef GAME_PORTRAIT_FUNCS_H
#define GAME_PORTRAIT_FUNCS_H

extern "C" {
void Portrait_Free(void *arg0);
void Portrait_FreeEvent(int arg0);
int Portrait_Load(int id, void *data, int n, unsigned char alternate, unsigned char option);
int Portrait_LoadEvent(int id, void *data, int n);
void Portrait_LoadTexture(int p0, int p1, int p2, int p3);
}

#endif
