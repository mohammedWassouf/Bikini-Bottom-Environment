#include "Common.h"
#include "Input.h"

Input::Input()
{
	mouseDX = mouseDY = 0.0f;
	wheelNotches = 0.0f;
	mouseLook = false;
	ReleaseAll();
}

void Input::KeyDown(int key)
{
	if (key < 0 || key > 255) return;
	if (!down[key]) pressed[key] = true;	// ignore keyboard auto-repeat
	down[key] = true;
}

void Input::KeyUp(int key)
{
	if (key < 0 || key > 255) return;
	down[key] = false;
}

void Input::ReleaseAll()
{
	for (int i = 0; i < 256; i++)
	{
		down[i] = false;
		pressed[i] = false;
	}
}

void Input::MouseWheel(int notches)
{
	wheelNotches += (float)notches;
}

bool Input::IsDown(int key) const
{
	return (key >= 0 && key < 256) && down[key];
}

bool Input::WasPressed(int key) const
{
	return (key >= 0 && key < 256) && pressed[key];
}

bool Input::IsMouseLook() const
{
	return mouseLook;
}

void Input::SetMouseLook(HWND hWnd, bool on)
{
	if (on == mouseLook) return;
	mouseLook = on;

	if (on)
	{
		// put the cursor in the middle of the window and hide it
		RECT rc;
		GetClientRect(hWnd, &rc);
		POINT centre = { rc.right / 2, rc.bottom / 2 };
		ClientToScreen(hWnd, &centre);
		SetCursorPos(centre.x, centre.y);
		ShowCursor(FALSE);
	}
	else
	{
		ShowCursor(TRUE);
	}
}

void Input::BeginFrame(HWND hWnd, bool windowActive)
{
	mouseDX = 0.0f;
	mouseDY = 0.0f;

	if (!mouseLook || !windowActive) return;

	// How far did the cursor move from the window centre? Then put it back.
	RECT rc;
	GetClientRect(hWnd, &rc);
	POINT centre = { rc.right / 2, rc.bottom / 2 };
	ClientToScreen(hWnd, &centre);

	POINT now;
	GetCursorPos(&now);

	mouseDX = (float)(now.x - centre.x);
	mouseDY = (float)(now.y - centre.y);

	SetCursorPos(centre.x, centre.y);
}

void Input::EndFrame()
{
	for (int i = 0; i < 256; i++) pressed[i] = false;
	wheelNotches = 0.0f;
}
