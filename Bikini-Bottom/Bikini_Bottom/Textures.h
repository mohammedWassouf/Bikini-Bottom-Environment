// Textures.h
// Loads every texture the environment needs and keeps them together.
//
//  * Looks for   assets/textures/<name>.bmp   (or .tga)
//  * If the file is missing, it builds a simple cartoon pattern in code instead,
//    so the project ALWAYS runs - you just drop your real textures in later.
//
// HOW TO ADD YOUR OWN TEXTURE (for the next people on the team):
//    1. add a member below:            GLTexture pineapple;
//    2. load it in LoadAll():           TryLoad(pineapple, "pineapple");
//    3. use it while drawing:           glEnable(GL_TEXTURE_2D);  textures.pineapple.Use();
// Use lower-case file names (the lecture GLTexture class lower-cases them).

#ifndef TEXTURES_H
#define TEXTURES_H

#include "lecture/gltexture.h"

class TextureLibrary
{
public:
	void LoadAll();

	// Tries to load assets/textures/<baseName>.bmp or .tga. Returns false if no file exists.
	bool TryLoad(GLTexture& tex, const char* baseName);

	// ----- Environment textures -----
	GLTexture sand;		// the sea floor        (sand.bmp)
	GLTexture road;		// roads and walkways   (road.bmp)
	GLTexture yard;		// the pad around a house plot (yard.bmp)

	// ----- [ADDED] Sea port textures -----
	GLTexture darkWood;	// dock and boats (darkWood.bmp)
	GLTexture sea;		// sea waves      (sea.bmp)

private:
	enum Pattern { PATTERN_SAND, PATTERN_COBBLE, PATTERN_YARD };

	void LoadOrBuild(GLTexture& tex, const char* baseName, Pattern fallback);
	void BuildPattern(GLTexture& tex, Pattern pattern);
};

#endif
