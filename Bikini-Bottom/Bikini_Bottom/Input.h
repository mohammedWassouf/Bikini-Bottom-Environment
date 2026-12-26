// Input.h
// Keeps track of the keyboard and the mouse so the other classes don't need
// to know anything about Windows messages.
//
// main.cpp feeds this class (KeyDown / KeyUp / MouseWheel) and everyone else
// only asks questions like:  input.IsDown('W')   or   input.WasPressed('B')

#ifndef INPUT_H
#define INPUT_H

class Input
{
public:
	Input();

	// ----- called by main.cpp (Windows messages) -----
	void KeyDown(int key);
	void KeyUp(int key);
	void ReleaseAll();						// e.g. when the window loses focus
	void MouseWheel(int notches);

	// ----- called by main.cpp once per frame -----
	void BeginFrame(HWND hWnd, bool windowActive);	// measures how far the mouse moved
	void EndFrame();								// forgets "pressed this frame" info

	// ----- mouse look (like an FPS game: cursor hidden and locked in the window) -----
	void SetMouseLook(HWND hWnd, bool on);
	bool IsMouseLook() const;

	// ----- used by everyone else -----
	bool IsDown(int key) const;			// true while the key is held
	bool WasPressed(int key) const;		// true only on the frame the key went down

	float mouseDX, mouseDY;				// mouse movement this frame (pixels)
	float wheelNotches;					// mouse wheel this frame (+ = forward)

private:
	bool down[256];
	bool pressed[256];
	bool mouseLook;
};

#endif
