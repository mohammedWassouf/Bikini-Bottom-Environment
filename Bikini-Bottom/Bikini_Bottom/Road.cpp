#include "Common.h"
#include "Road.h"
#include "Shapes.h"
#include "WorldConfig.h"

// ---------------------------------------------------------------------------
// Road
// ---------------------------------------------------------------------------
Road::Road(const char* roadName, float startX, float startZ, float endX, float endZ,
		   float roadWidth, bool hasCenterLine)
{
	strncpy(name, roadName, sizeof(name) - 1);
	name[sizeof(name) - 1] = 0;

	x1 = startX;  z1 = startZ;
	x2 = endX;    z2 = endZ;
	width = roadWidth;
	dashed = hasCenterLine;

	float dx = x2 - x1;
	float dz = z2 - z1;
	length = sqrtf(dx * dx + dz * dz);
	dirX = dx / length;
	dirZ = dz / length;
}

void Road::DrawSurface() const
{
	// perpendicular to the direction = the "sideways" of the road
	float sideX = -dirZ * width * 0.5f;
	float sideZ =  dirX * width * 0.5f;

	float corners[4][2] = {
		{ x1 + sideX, z1 + sideZ },
		{ x2 + sideX, z2 + sideZ },
		{ x2 - sideX, z2 - sideZ },
		{ x1 - sideX, z1 - sideZ }
	};

	Shapes::DrawGroundQuad(corners, World::ROAD_Y, World::ROAD_TILE);
}

void Road::DrawDash(float startDistance, float dashLength, float dashWidth) const
{
	float ax = x1 + dirX * startDistance;
	float az = z1 + dirZ * startDistance;
	float bx = x1 + dirX * (startDistance + dashLength);
	float bz = z1 + dirZ * (startDistance + dashLength);

	float sideX = -dirZ * dashWidth * 0.5f;
	float sideZ =  dirX * dashWidth * 0.5f;

	float corners[4][2] = {
		{ ax + sideX, az + sideZ },
		{ bx + sideX, bz + sideZ },
		{ bx - sideX, bz - sideZ },
		{ ax - sideX, az - sideZ }
	};

	Shapes::DrawGroundQuad(corners, World::DASH_Y, 1.0f);
}

bool Road::Contains(float px, float pz, float margin) const
{
	float dx = px - x1;
	float dz = pz - z1;

	float along  = dx * dirX + dz * dirZ;		// distance along the road
	float across = dx * -dirZ + dz * dirX;		// distance from the centre line

	return along  > -margin && along  < length + margin &&
		   fabsf(across) < width * 0.5f + margin;
}

// ---------------------------------------------------------------------------
// RoadNetwork
// ---------------------------------------------------------------------------
void RoadNetwork::AddRoad(const char* name, float x1, float z1, float x2, float z2, float width, bool dashed)
{
	roads.push_back(Road(name, x1, z1, x2, z2, width, dashed));
}

void RoadNetwork::Build()
{
	roads.clear();

	// The main street: houses of SpongeBob, Squidward and Patrick are on its north side.
	// Its east end touches the reserved SEA PORT area (World::PORT_ZONE).
	AddRoad("Conch Street",  -95.0f, 0.0f,  105.0f,  0.0f, 10.0f, true);

	// A side street going south: the Krusty Krab and the Chum Bucket face each other on it.
	AddRoad("Krusty Lane",     0.0f, 0.0f,    0.0f, 75.0f,  8.0f, true);

	// A street running along the back, so the town is a connected network.
	AddRoad("South Avenue",  -95.0f, 75.0f,  95.0f, 75.0f, 10.0f, true);
}

void RoadNetwork::DrawSurfaces(TextureLibrary& textures)
{
	glEnable(GL_TEXTURE_2D);
	textures.road.Use();
	glColor3f(0.95f, 0.95f, 1.0f);

	for (size_t i = 0; i < roads.size(); i++)
		roads[i].DrawSurface();

	glDisable(GL_TEXTURE_2D);
}

bool RoadNetwork::IsOnAnotherRoad(int self, float px, float pz) const
{
	for (int i = 0; i < (int)roads.size(); i++)
	{
		if (i != self && roads[i].Contains(px, pz, 1.0f))
			return true;
	}
	return false;
}

void RoadNetwork::DrawMarkings()
{
	const float DASH_LENGTH = 3.0f;
	const float DASH_GAP    = 3.0f;
	const float DASH_WIDTH  = 0.4f;

	glColor3f(1.0f, 0.82f, 0.15f);		// cartoon yellow

	for (int i = 0; i < (int)roads.size(); i++)
	{
		const Road& road = roads[i];
		if (!road.dashed) continue;

		for (float s = 2.0f; s + DASH_LENGTH < road.length - 2.0f; s += DASH_LENGTH + DASH_GAP)
		{
			// don't paint dashes in the middle of a crossing
			float startX = road.x1 + road.dirX * s;
			float startZ = road.z1 + road.dirZ * s;
			float endX   = road.x1 + road.dirX * (s + DASH_LENGTH);
			float endZ   = road.z1 + road.dirZ * (s + DASH_LENGTH);

			if (IsOnAnotherRoad(i, startX, startZ) || IsOnAnotherRoad(i, endX, endZ))
				continue;

			road.DrawDash(s, DASH_LENGTH, DASH_WIDTH);
		}
	}
}
