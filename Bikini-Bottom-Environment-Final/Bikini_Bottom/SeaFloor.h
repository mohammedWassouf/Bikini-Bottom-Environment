// SeaFloor.h
// The sand ground of Bikini Bottom.
// It is one flat, very large square split into small tiles (so fog and
// lighting look right even on big polygons).

#ifndef SEAFLOOR_H
#define SEAFLOOR_H

#include "Textures.h"

class SeaFloor
{
public:
	void Draw(TextureLibrary& textures);
};

#endif
