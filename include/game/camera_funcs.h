#ifndef GAME_CAMERA_FUNCS_H
#define GAME_CAMERA_FUNCS_H

typedef struct Camera Camera;
typedef struct Mat4 Mat4;
typedef struct Vec3 Vec3;
typedef struct Vec3W Vec3W;

#ifdef __cplusplus
extern "C" {
#endif
void Camera_ApplyProjection(void *c);
void Camera_ApplyView(void *c);
void Camera_ApplyViewport(Camera *c);
void Camera_BuildProjection(Camera *c);
void Camera_BuildView(Camera *c);
Camera *Camera_Ctor(Camera *c);
void Camera_Dtor(void *p, int flag);
float Camera_GetFar(Camera *c);
Mat4 *Camera_GetInverseRotation(Camera *c);
void *Camera_GetListenerMatrix(Camera *cam);
float Camera_GetNear(Camera *c);
float *Camera_GetProjection(Camera *c);
void *Camera_GetView(Camera *c);
float Camera_GetYaw(Camera *c);
Vec3 *Camera_Project(Camera *cam, Vec3 *dst, Vec3 *src);
void Camera_SetEye(Camera *c, const Vec3W *v);
void Camera_SetFar(Camera *c, float v);
void Camera_SetFov(Camera *c, float v);
void Camera_SetHeight(Camera *c, int v);
void Camera_SetNear(Camera *c, float v);
void Camera_SetTarget(Camera *c, const Vec3W *v);
void Camera_SetUp(Camera *c, const Vec3W *v);
void Camera_SetWidth(Camera *c, int v);
int Camera_TestSphere(Camera *o, void *a, float t);
void Camera_UpdateFrustum(Camera *camera);
#ifdef __cplusplus
}
#endif

#endif
