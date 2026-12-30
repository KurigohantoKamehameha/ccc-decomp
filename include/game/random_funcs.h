#ifndef GAME_RANDOM_FUNCS_H
#define GAME_RANDOM_FUNCS_H

typedef struct Mat4A Mat4A;
typedef struct Vec3 Vec3;

#ifdef __cplusplus
extern "C" {
#endif
float Random_Float01(void);
float Random_FloatHalf(void);
float Random_FloatSigned(void);
void Random_Init(void);
unsigned int Random_Next(void);
int Random_Range(int unused, int low, int high);
void Random_Seed(int seed);
void Random_ShuffleInts(int *values, int count);
float Random_Sign(void);
void *Random_VecHalf(Vec3 *vector);
void Random_VecInBox(void *out, Vec3 *p1);
void Random_VecInSphere(Vec3 *out, float *size);
void Random_VecOnCircle(Vec3 *out, float *radius);
void Random_VecOnSphere(Mat4A *p0, float radius);
#ifdef __cplusplus
}
#endif

#endif
