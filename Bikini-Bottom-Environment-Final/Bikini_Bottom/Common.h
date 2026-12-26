// Common.h
// Every .cpp file in the project includes this FIRST.
// It pulls in Windows + OpenGL once, so we don't repeat the same includes everywhere.

#ifndef COMMON_H
#define COMMON_H

// The lecture code (GLTexture.h) uses plain "char" strings, so we make sure
// Windows functions like MessageBox / CreateWindowEx use the ANSI version too.
#ifdef UNICODE
#undef UNICODE
#endif
#ifdef _UNICODE
#undef _UNICODE
#endif

#include <windows.h>		// Header File For Windows
#include <gl/gl.h>			// Header File For The OpenGL32 Library
#include <gl/glu.h>			// Header File For The GLu32 Library
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(lib, "opengl32.lib")	// to link OpenGL
#pragma comment(lib, "glu32.lib")		// to link GLU
#pragma comment(lib, "glaux.lib")		// to link GLAUX (the lecture texture loader needs it)

#endif
