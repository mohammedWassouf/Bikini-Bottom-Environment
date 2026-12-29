// WorldConfig.h
// ---------------------------------------------------------------------------
// ONE place for every number that describes the world (sizes, heights, colours).
// If something looks too big / too dark / too far, change it HERE and nowhere else.
//
// Coordinate system (same as the lectures):
//      +X = east (right)      +Y = up      +Z = south (towards the viewer)
// The sea floor (sand) is at Y = 0 and the water surface is at Y = SURFACE_Y.
// ---------------------------------------------------------------------------

#ifndef WORLD_CONFIG_H
#define WORLD_CONFIG_H

namespace World
{
	// ----- A simple colour holder (r, g, b from 0 to 1) -----
	struct Color3
	{
		float r, g, b;
	};

	// ----- A flat rectangle on the ground (used for reserved areas) -----
	struct Rect
	{
		float minX, maxX, minZ, maxZ;
	};

	// ----- Size of the world -----
	const float PLAY_HALF_SIZE   = 150.0f;	// walkable area: X and Z from -150 to +150
	const float GROUND_HALF_SIZE = 460.0f;	// the sand is MUCH bigger so you never see its edge
	const float FLOOR_Y          = 0.0f;	// height of the sand
	const float SURFACE_Y        = 70.0f;	// height of the water surface (the "sky")
	const float ROCKET_PAD_X = -68.0f;
	const float ROCKET_PAD_Z = -19.0f;
	// ----- Projection -----
	const float FIELD_OF_VIEW = 60.0f;
	const float NEAR_PLANE    = 0.5f;
	const float FAR_PLANE     = 520.0f;

	// ----- Fog (this is what makes us feel "inside the water") -----
	const float FOG_START = 20.0f;			// fog begins this far from the camera
	const float FOG_END   = 140.0f;			// everything is fully fog-coloured after this
	const float FOG_COLOR_MAX_Y = 8.0f;		// fog colour stops getting lighter above this height
	const float BACKDROP_RADIUS = 450.0f;	// size of the big gradient cylinder around us

	// ----- Water colours: from the sand up to the surface (dark -> light) -----
	const Color3 WATER_DEEP = { 0.06f, 0.34f, 0.60f };	// near the sea floor
	const Color3 WATER_MID  = { 0.14f, 0.62f, 0.82f };	// half way up
	const Color3 WATER_TOP  = { 0.60f, 0.94f, 0.97f };	// just under the surface (bright)

	// ----- Heights of flat things lying on the sand (avoids flickering layers) -----
	const float ROAD_Y      = 0.04f;
	const float LOT_RIM_Y   = 0.05f;
	const float LOT_PAD_Y   = 0.07f;
	const float DASH_Y      = 0.08f;
	const float WALKWAY_Y   = 0.09f;

	// ----- How big one texture repeat is, in world units -----
	const float SAND_TILE = 14.0f;
	const float ROAD_TILE = 8.0f;
	const float YARD_TILE = 10.0f;

	// ----- Reserved area for the SEA PORT (nothing is built here yet!) -----
	// The east end of Conch Street leads straight into it.
	const Rect PORT_ZONE = { 105.0f, 145.0f, -35.0f, 35.0f };

	// ----- Where the texture files are (relative to the folder you run the .exe from) -----
	#define TEXTURE_DIR "assets/textures/"
	#define MODEL_DIR   "assets/models/"
}

#endif
