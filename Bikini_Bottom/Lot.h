// Lot.h
// A "lot" (plot) is the reserved piece of ground where ONE building will stand.
//
//   * Lot          - one plot: position, size, which way it faces, + drawing of the
//                    empty yard and the walkway to the road (NO house yet).
//   * TownLayout   - the list of all plots (Bikini Bottom's map).
//
// ===== HOW TO PUT YOUR HOUSE ON ITS LOT (for the next person) =====
//
//      Lot* lot = town.Find(LotName::SpongeBob);
//
//      lot->BeginLocalSpace();          // now (0,0,0) = centre of the plot on the ground
//          pineapple.Draw();            //     +Z = the side facing the road
//      lot->EndLocalSpace();            //     +X = to the right when you face the road
//
// Draw your model so it stands at (0,0,0), facing +Z, and it will always sit
// correctly, whatever the lot's position or rotation is.

#ifndef LOT_H
#define LOT_H

#include <vector>
#include "Textures.h"
#include "WorldConfig.h"

// Names of the lots (use these instead of typing strings, so typos become compile errors)
namespace LotName
{
	const char* const SpongeBob     = "SpongeBob";		// pineapple
	const char* const Squidward     = "Squidward";		// easter-island head (middle)
	const char* const Patrick       = "Patrick";		// rock
	const char* const KrustyKrab    = "KrustyKrab";		// the burger restaurant
	const char* const ChumBucket    = "ChumBucket";		// across from the Krusty Krab
	const char* const SandyTreedome = "SandyTreedome";
	const char* const Spare1        = "Spare1";			// free plots for any future building
	const char* const Spare2        = "Spare2";
	const char* const Spare3        = "Spare3";
}

class Lot
{
public:
	Lot(const char* lotName, float centerX, float centerZ, float facingDegrees,
		float lotWidth, float lotDepth);

	char  name[32];
	float x, z;					// centre of the plot on the ground
	float facing;				// degrees. 0 = front looks to +Z (south), 90 = +X (east),
								//          180 = -Z (north), 270 = -X (west)
	float width, depth;			// size of the plot (width = side to side, depth = front to back)
	float walkwayLength;		// the little path from the front of the plot to the road
	float walkwayWidth;

	// Everything between these two calls is drawn in the lot's own space
	void BeginLocalSpace() const;
	void EndLocalSpace() const;

	// Convert a point in lot space to world space (handy for doors, paths, characters...)
	void LocalToWorld(float localX, float localZ, float& worldX, float& worldZ) const;

	void DrawGround(TextureLibrary& textures) const;	// the empty yard + walkway
};

class TownLayout
{
public:
	void Build();											// creates all the lots

	void DrawGrounds(TextureLibrary& textures);
	void DrawPortZoneMarker();								// orange outline of the future sea port

	Lot* Find(const char* name);							// returns NULL if no such lot
	int  Count() const { return (int)lots.size(); }
	Lot& Get(int index) { return lots[index]; }

private:
	void AddLot(const Lot& lot);
	std::vector<Lot> lots;
};

#endif
