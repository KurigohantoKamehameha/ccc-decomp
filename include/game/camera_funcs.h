#ifndef GAME_CAMERA_FUNCS_H
#define GAME_CAMERA_FUNCS_H

typedef struct Camera Camera;
typedef struct Mat4 Mat4;
typedef struct Vec3 Vec3;
typedef struct Vec3W Vec3W;

#ifdef __cplusplus
extern "C" {
#endif
void Camera_ApplyProjection(void *camera);
void Camera_ApplyView(void *camera);
void Camera_ApplyViewport(Camera *camera);
void Camera_BuildProjection(Camera *camera);
void Camera_BuildView(Camera *camera);
Camera *Camera_Ctor(Camera *camera);
void Camera_Dtor(void *camera, int flag);
float Camera_GetFar(Camera *camera);
Mat4 *Camera_GetInverseRotation(Camera *camera);
void *Camera_GetListenerMatrix(Camera *camera);
float Camera_GetNear(Camera *camera);
float *Camera_GetProjection(Camera *camera);
void *Camera_GetView(Camera *camera);
float Camera_GetYaw(Camera *camera);
Vec3 *Camera_Project(Camera *camera, Vec3 *dst, Vec3 *src);
void Camera_SetEye(Camera *camera, const Vec3W *eye);
void Camera_SetFar(Camera *camera, float zFar);
void Camera_SetFov(Camera *camera, float fov);
void Camera_SetHeight(Camera *camera, int height);
void Camera_SetNear(Camera *camera, float zNear);
void Camera_SetTarget(Camera *camera, const Vec3W *target);
void Camera_SetUp(Camera *camera, const Vec3W *up);
void Camera_SetWidth(Camera *camera, int width);
int Camera_TestSphere(Camera *camera, void *center, float radius);
void Camera_UpdateFrustum(Camera *camera);
#ifdef __cplusplus
}
#endif

#endif
