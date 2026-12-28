#ifndef GAME_COLOR8888_FUNCS_H
#define GAME_COLOR8888_FUNCS_H

typedef struct Rgba Rgba;

#ifdef __cplusplus
extern "C" {
#endif
Rgba Color8888_ToGray(Rgba color);
Rgba Color8888_ToSepia(Rgba color);
#ifdef __cplusplus
}
#endif

#endif
