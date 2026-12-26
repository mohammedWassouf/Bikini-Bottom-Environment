// Camera.h
// A "spectator" camera: it flies freely in every direction (like creative /
// spectator mode in games). Later we can make a second class (e.g. WalkCamera)
// that stays on the ground, and the Scene only needs to call Update() and Apply().
//
// Controls:
//      W A S D        move forward / left / back / right (along where you look)
//      Space or E     go up            Ctrl or Q   go down
//      Shift          move faster      Mouse wheel change the base speed
//      Mouse          look around      (arrow keys also work)

#ifndef CAMERA_H
#define CAMERA_H

#include "Input.h"

class Camera
{
public:
	Camera();

	void SetPosition(float newX, float newY, float newZ);
	void SetLook(float newYaw, float newPitch);

	void Update(const Input& input, float dt);	// move + rotate
	void Apply();								// call right after glLoadIdentity()

	// Position (public so other classes can read it, e.g. for fog and the sun)
	float x, y, z;

	// Direction in degrees. yaw 0 = looking towards -Z. pitch > 0 = looking up.
	float yaw, pitch;

	float moveSpeed;			// units per second
	float fastMultiplier;		// speed multiplier while Shift is held
	float mouseSensitivity;		// degrees per pixel
	float turnSpeed;			// degrees per second (arrow keys)

private:
	void KeepInsideWater();
};

#endif
