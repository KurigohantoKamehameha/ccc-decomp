#ifndef GAME_COLOR8888_FUNCS_H
#define GAME_COLOR8888_FUNCS_H

typedef struct Rgba Rgba;

#ifdef __cplusplus
extern "C" {
#endif
Rgba Color8888_ToGray(Rgba c);
Rgba Color8888_ToSepia(Rgba c);
#ifdef __cplusplus
}
#endif

#endif
