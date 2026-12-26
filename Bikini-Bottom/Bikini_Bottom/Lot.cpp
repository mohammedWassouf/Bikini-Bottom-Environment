#include "Common.h"
#include "Lot.h"
#include "Shapes.h"

// ---------------------------------------------------------------------------
// Lot
// ---------------------------------------------------------------------------
Lot::Lot(const char* lotName, float centerX, float centerZ, float facingDegrees,
		 float lotWidth, float lotDepth)
{
	strncpy(name, lotName, sizeof(name) - 1);
	name[sizeof(name) - 1] = 0;

	x = centerX;
	z = centerZ;
	facing = facingDegrees;
	width = lotWidth;
	depth = lotDepth;

	walkwayLength = 4.0f;
	walkwayWidth = 3.0f;
}

void Lot::BeginLocalSpace() const
{
	glPushMatrix();
	glTranslatef(x, 0.0f, z);
	glRotatef(facing, 0.0f, 1.0f, 0.0f);
}

void Lot::EndLocalSpace() const
{
	glPopMatrix();
}

void Lot::LocalToWorld(float localX, float localZ, float& worldX, float& worldZ) const
{
	float a = facing * 3.14159265f / 180.0f;
	worldX = x + localX * cosf(a) + localZ * sinf(a);
	worldZ = z - localX * sinf(a) + localZ * cosf(a);
}

void Lot::DrawGround(TextureLibrary& textures) const
{
	float halfW = width * 0.5f;
	float halfD = depth * 0.5f;

	BeginLocalSpace();

	// 1) a darker sand rim around the yard (gives the cartoon "outline" look)
	glColor3f(0.78f, 0.62f, 0.30f);
	Shapes::DrawGroundRect(-halfW - 0.7f, -halfD - 0.7f, halfW + 0.7f, halfD + 0.7f, World::LOT_RIM_Y, 1.0f);

	glEnable(GL_TEXTURE_2D);

	// 2) the yard itself
	textures.yard.Use();
	glColor3f(1.0f, 1.0f, 1.0f);
	Shapes::DrawGroundRect(-halfW, -halfD, halfW, halfD, World::LOT_PAD_Y, World::YARD_TILE);

	// 3) the walkway from the front of the plot to the road
	textures.road.Use();
	glColor3f(1.0f, 0.95f, 0.85f);
	Shapes::DrawGroundRect(-walkwayWidth * 0.5f, halfD, walkwayWidth * 0.5f, halfD + walkwayLength,
						   World::WALKWAY_Y, World::ROAD_TILE);

	glDisable(GL_TEXTURE_2D);

	EndLocalSpace();
}

// ---------------------------------------------------------------------------
// TownLayout
// ---------------------------------------------------------------------------
void TownLayout::AddLot(const Lot& lot)
{
	lots.push_back(lot);
}

// Map seen from above (north = up, east = right):
//
//   Spare1   SpongeBob   Squidward   Patrick   SandyTreedome
//   ======================= Conch Street =======================> [ SEA PORT area ]
//        Spare2        |  KrustyKrab | ChumBucket |        Spare3
//                      |  Krusty Lane (goes south)|
//   ====================== South Avenue ======================
//
// Conch Street is 10 wide (z from -5 to +5) and Krusty Lane is 8 wide (x from -4 to +4).
// Every lot is placed 4 units away from the road edge, with a walkway in between.
void TownLayout::Build()
{
	lots.clear();

	// ----- North side of Conch Street, facing south (facing = 0) -----
	//     name                        x      z     facing  width  depth
	AddLot(Lot(LotName::Spare1,       -68.0f, -19.0f,   0.0f, 24.0f, 20.0f));
	AddLot(Lot(LotName::SpongeBob,    -34.0f, -19.0f,   0.0f, 24.0f, 20.0f));
	AddLot(Lot(LotName::Squidward,      0.0f, -19.0f,   0.0f, 24.0f, 20.0f));	// in the middle
	AddLot(Lot(LotName::Patrick,       34.0f, -19.0f,   0.0f, 24.0f, 20.0f));
	AddLot(Lot(LotName::SandyTreedome, 72.0f, -21.0f,   0.0f, 30.0f, 24.0f));

	// ----- Krusty Lane: the two restaurants face each other -----
	AddLot(Lot(LotName::KrustyKrab,   -18.0f,  35.0f,  90.0f, 24.0f, 20.0f));	// faces east
	AddLot(Lot(LotName::ChumBucket,    18.0f,  35.0f, 270.0f, 24.0f, 20.0f));	// faces west

	// ----- South side of Conch Street, facing north (facing = 180) -----
	AddLot(Lot(LotName::Spare2,       -55.0f,  19.0f, 180.0f, 24.0f, 20.0f));
	AddLot(Lot(LotName::Spare3,        55.0f,  19.0f, 180.0f, 24.0f, 20.0f));
}

Lot* TownLayout::Find(const char* name)
{
	for (size_t i = 0; i < lots.size(); i++)
	{
		if (strcmp(lots[i].name, name) == 0)
			return &lots[i];
	}
	return NULL;
}

void TownLayout::DrawGrounds(TextureLibrary& textures)
{
	for (size_t i = 0; i < lots.size(); i++)
		lots[i].DrawGround(textures);
}

void TownLayout::DrawPortZoneMarker()
{
	const World::Rect& p = World::PORT_ZONE;

	glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LINE_BIT);
	glDisable(GL_LIGHTING);
	glDisable(GL_TEXTURE_2D);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	// soft orange floor
	glColor4f(1.0f, 0.55f, 0.1f, 0.25f);
	glBegin(GL_QUADS);
		glVertex3f(p.minX, 0.12f, p.minZ);
		glVertex3f(p.minX, 0.12f, p.maxZ);
		glVertex3f(p.maxX, 0.12f, p.maxZ);
		glVertex3f(p.maxX, 0.12f, p.minZ);
	glEnd();

	// bright outline
	glLineWidth(3.0f);
	glColor4f(1.0f, 0.55f, 0.1f, 1.0f);
	glBegin(GL_LINE_LOOP);
		glVertex3f(p.minX, 0.15f, p.minZ);
		glVertex3f(p.minX, 0.15f, p.maxZ);
		glVertex3f(p.maxX, 0.15f, p.maxZ);
		glVertex3f(p.maxX, 0.15f, p.minZ);
	glEnd();

	glPopAttrib();
}
