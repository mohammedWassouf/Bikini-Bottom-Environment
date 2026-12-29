#include "Common.h"
#include "Scene.h"
#include "WorldConfig.h"
#include "KrabCollision.h"
#include "Home1.h"

// إعدادات بيت شفيق داخل قطعة الأرض تبعه
static Home1Config SquidwardHomeConfig()
{
	Home1Config config;
	config.centerX = 0.0f;		// نص قطعة الأرض
	config.centerZ = 0.0f;
	config.baseY = 0.05f;
	config.yawDegrees = 0.0f;	// الباب باتجاه الطريق
	config.scale = 0.05f;		// تصغير البيت ليناسب العالم
	return config;
}

Scene::Scene()
{
	showPortZone = false;		// [CHANGED] was true: the port is built now (P shows the area)
}

void Scene::Init()
{
	textures.LoadAll();
	sun.Init();
	roads.Build();
	town.Build();

	camera.SetPosition(0.0f, 7.0f, 40.0f);		// start on Conch Street, looking at the houses
	camera.SetLook(0.0f, -8.0f);

	LoadAssets();
}

void Scene::Update(float dt, const Input& input)
{
	// Preserve the existing movement; filter only collisions with the restaurant.
	float oldX = camera.x, oldY = camera.y, oldZ = camera.z;
	camera.Update(input, dt);
	Lot* restaurantLot = town.Find(LotName::KrustyKrab);
	if (restaurantLot != NULL)
		krustyKrab.Update(dt, input, *restaurantLot, camera, oldX, oldY, oldZ);

	// منع اختراق حيطان بيت شفيق
	Lot* squidLot = town.Find(LotName::Squidward);
	if (squidLot != NULL && camera.y < 27.0f)
	{
		KrabCollision::Point before = KrabCollision::WorldToLocal(*squidLot,
			KrabCollision::Point(oldX, oldY, oldZ));
		KrabCollision::Point after = KrabCollision::WorldToLocal(*squidLot,
			KrabCollision::Point(camera.x, camera.y, camera.z));
		if (!home1CanMove(before.x, before.z, after.x, after.z, SquidwardHomeConfig()))
		{
			camera.x = oldX;
			camera.z = oldZ;
		}
	}

	water.Update(dt);
	port.Update(dt);			// [ADDED]
	port.Collide(camera.x, camera.y, camera.z);	// [ADDED] after everything moved
	park.Update(dt, camera.x, camera.y, camera.z);
	park.Collide(camera.x, camera.y, camera.z);
	if (input.WasPressed('R')) rocket.Launch();
	rocket.Update(dt);

	if (input.WasPressed('P')) showPortZone = !showPortZone;
}

void Scene::Draw()
{
	// (source.cpp has already cleared the screen and reset the modelview matrix)

	// ----- the camera (everything after this is placed in the world) -----
	camera.Apply();

	// ----- 1) water gradient, surface and the sun's glow (no fog, no light) -----
	float sunDirection[3];
	sun.GetDirection(sunDirection);
	water.DrawBackdrop(camera.x, camera.y, camera.z, sunDirection);

	// ----- 2) lights and fog for everything in the world -----
	sun.Apply();
	water.ApplyFog(camera.y);
	glColor3f(1.0f, 1.0f, 1.0f);

	// ----- 3) the sand -----
	seaFloor.Draw(textures);

	// ----- 4) flat things lying on the sand (the offset stops them flickering) -----
	glEnable(GL_POLYGON_OFFSET_FILL);
	glPolygonOffset(-1.0f, -1.0f);
	roads.DrawSurfaces(textures);
	town.DrawGrounds(textures);
	roads.DrawMarkings();
	glDisable(GL_POLYGON_OFFSET_FILL);

	// ----- 5) things standing on the sand -----
	if (showPortZone)     town.DrawPortZoneMarker();

	DrawBuildings();
	DrawProps();
	port.DrawWater(textures);	// [ADDED] transparent, so after opaque objects
	park.DrawTransparent();

	// Draw glass after every opaque object, with depth testing still enabled.
	Lot* restaurantLot = town.Find(LotName::KrustyKrab);
	if (restaurantLot != NULL)
	{
		KrabCollision::Point local = KrabCollision::WorldToLocal(*restaurantLot,
			KrabCollision::Point(camera.x, camera.y, camera.z));
		restaurantLot->BeginLocalSpace();
		krustyKrab.DrawTransparent(local.x, local.y, local.z);
		restaurantLot->EndLocalSpace();
	}

	glFlush();
}

// ===========================================================================
//  TEAM HOOKS - the next people on the project work below this line
// ===========================================================================

// Load your models and textures here. This runs once at start-up.
void Scene::LoadAssets()
{
	park.Build();
}

// Draw the buildings. Each building goes on its own lot (see Lot.h).
void Scene::DrawBuildings()
{
	Lot* squidLot = town.Find(LotName::Squidward);
	if (squidLot != NULL)
	{
		squidLot->BeginLocalSpace();
		drawHome1(SquidwardHomeConfig());
		squidLot->EndLocalSpace();
	}

	Lot* rockLot = town.Find(LotName::Patrick);
	if (rockLot != NULL)
	{
		rockLot->BeginLocalSpace();
		rockHouse.Draw();
		rockLot->EndLocalSpace();
	}

	Lot* restaurantLot = town.Find(LotName::KrustyKrab);
	if (restaurantLot != NULL)
	{
		restaurantLot->BeginLocalSpace();
		krustyKrab.DrawOpaque(textures, restaurantLot->depth, restaurantLot->walkwayWidth);
		restaurantLot->EndLocalSpace();
	}
}

// Anything that is not a building: rocks, sea flowers, jellyfish, characters...
void Scene::DrawProps()
{
	port.DrawOpaque(textures);	// [ADDED]
	park.DrawOpaque(textures);
	rocket.Draw();
}