// SunLight.h
// The sun above the water surface. It lights the whole world from above
// (a "directional" light: the rays are parallel, like the real sun).
//
// The look is a little cartoonish on purpose: a strong, bright ambient light
// so the shadows never go black, plus a warm diffuse light from the sun.

#ifndef SUNLIGHT_H
#define SUNLIGHT_H

class SunLight
{
public:
	SunLight();

	void Init();							// call once after OpenGL is ready
	void Apply();							// call EVERY frame, right AFTER camera.Apply()

	// Direction pointing TOWARDS the sun (used to draw the sun glow in the water)
	void GetDirection(float out[3]) const;

private:
	float direction[3];
};

#endif
