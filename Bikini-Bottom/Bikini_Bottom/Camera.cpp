#include "Common.h"
#include "Camera.h"
#include "WorldConfig.h"
#include "lecture/math3d.h"		// m3dDegToRad() from the lectures

Camera::Camera()
{
	x = 0.0f;  y = 7.0f;  z = 40.0f;
	yaw = 0.0f;
	pitch = -8.0f;

	moveSpeed = 14.0f;
	fastMultiplier = 3.0f;
	mouseSensitivity = 0.15f;
	turnSpeed = 90.0f;
}

void Camera::SetPosition(float newX, float newY, float newZ)
{
	x = newX;  y = newY;  z = newZ;
}

void Camera::SetLook(float newYaw, float newPitch)
{
	yaw = newYaw;
	pitch = newPitch;
}

void Camera::Update(const Input& input, float dt)
{
	// ---------- looking around ----------
	yaw   -= input.mouseDX * mouseSensitivity;		// mouse right -> turn right
	pitch -= input.mouseDY * mouseSensitivity;		// mouse up    -> look up

	if (input.IsDown(VK_LEFT))  yaw   += turnSpeed * dt;
	if (input.IsDown(VK_RIGHT)) yaw   -= turnSpeed * dt;
	if (input.IsDown(VK_UP))    pitch += turnSpeed * dt;
	if (input.IsDown(VK_DOWN))  pitch -= turnSpeed * dt;

	if (pitch >  89.0f) pitch =  89.0f;				// don't flip upside down
	if (pitch < -89.0f) pitch = -89.0f;
	if (yaw > 360.0f)  yaw -= 360.0f;
	if (yaw < -360.0f) yaw += 360.0f;

	// ---------- mouse wheel changes the speed ----------
	if (input.wheelNotches != 0.0f)
	{
		moveSpeed *= powf(1.15f, input.wheelNotches);
		if (moveSpeed < 2.0f)  moveSpeed = 2.0f;
		if (moveSpeed > 80.0f) moveSpeed = 80.0f;
	}

	// ---------- direction vectors from yaw / pitch ----------
	float yawRad   = (float)m3dDegToRad(yaw);
	float pitchRad = (float)m3dDegToRad(pitch);

	float forwardX = -sinf(yawRad) * cosf(pitchRad);
	float forwardY =  sinf(pitchRad);
	float forwardZ = -cosf(yawRad) * cosf(pitchRad);

	float rightX =  cosf(yawRad);
	float rightZ = -sinf(yawRad);

	// ---------- moving ----------
	float speed = moveSpeed;
	if (input.IsDown(VK_SHIFT)) speed *= fastMultiplier;
	float step = speed * dt;

	if (input.IsDown('W')) { x += forwardX * step;  y += forwardY * step;  z += forwardZ * step; }
	if (input.IsDown('S')) { x -= forwardX * step;  y -= forwardY * step;  z -= forwardZ * step; }
	if (input.IsDown('D')) { x += rightX * step;    z += rightZ * step; }
	if (input.IsDown('A')) { x -= rightX * step;    z -= rightZ * step; }

	if (input.IsDown(VK_SPACE) || input.IsDown('E'))   y += step;
	if (input.IsDown(VK_CONTROL) || input.IsDown('Q')) y -= step;

	KeepInsideWater();
}

// Stay between the sand and the surface, and inside the playable map.
void Camera::KeepInsideWater()
{
	float limit = World::PLAY_HALF_SIZE - 5.0f;

	if (x >  limit) x =  limit;
	if (x < -limit) x = -limit;
	if (z >  limit) z =  limit;
	if (z < -limit) z = -limit;

	if (y < World::FLOOR_Y + 0.8f)    y = World::FLOOR_Y + 0.8f;
	if (y > World::SURFACE_Y - 1.5f)  y = World::SURFACE_Y - 1.5f;
}

void Camera::Apply()
{
	// The view transformation is the OPPOSITE of the camera's own movement
	glRotatef(-pitch, 1.0f, 0.0f, 0.0f);
	glRotatef(-yaw,   0.0f, 1.0f, 0.0f);
	glTranslatef(-x, -y, -z);
}
