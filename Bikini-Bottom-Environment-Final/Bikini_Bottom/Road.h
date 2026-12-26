// Road.h
// A Road is one straight strip on the ground.
// RoadNetwork owns all the roads and draws them.
//
// To add a road, add ONE line in RoadNetwork::Build() (Road.cpp):
//      AddRoad("Name", startX, startZ, endX, endZ, width, true);

#ifndef ROAD_H
#define ROAD_H

#include <vector>
#include "Textures.h"

class Road
{
public:
	Road(const char* roadName, float startX, float startZ, float endX, float endZ,
		 float roadWidth, bool hasCenterLine);

	char  name[32];
	float x1, z1, x2, z2;		// start and end (centre of the road)
	float width;
	bool  dashed;				// yellow dashed line in the middle?

	float length;
	float dirX, dirZ;			// unit direction from start to end

	void DrawSurface() const;											// textured strip (texture must be bound)
	void DrawDash(float startDistance, float dashLength, float dashWidth) const;
	bool Contains(float px, float pz, float margin) const;				// is this ground point on the road?
};

class RoadNetwork
{
public:
	void Build();							// creates all the roads of Bikini Bottom

	void DrawSurfaces(TextureLibrary& textures);
	void DrawMarkings();					// the yellow dashes

	int  Count() const { return (int)roads.size(); }
	const Road& Get(int index) const { return roads[index]; }

private:
	void AddRoad(const char* name, float x1, float z1, float x2, float z2, float width, bool dashed);
	bool IsOnAnotherRoad(int self, float px, float pz) const;

	std::vector<Road> roads;
};

#endif
