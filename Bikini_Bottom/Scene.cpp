#include "Common.h"
#include "Scene.h"
#include "WorldConfig.h"

Scene::Scene()
{
	showPortZone = true;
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
	camera.Update(input, dt);
	water.Update(dt);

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

	// ----- 5) things standing on the sand (the houses will go here later) -----
	if (showPortZone)     town.DrawPortZoneMarker();

	DrawBuildings();
	DrawProps();

	glFlush();
}

// ===========================================================================
//  TEAM HOOKS - the next people on the project work below this line
// ===========================================================================

// Load your models and textures here. This runs once at start-up.
void Scene::LoadAssets()
{
	// EXAMPLE:
	//     pineapple.Load(MODEL_DIR "pineapple.3ds");        // Model_3DS member in Scene.h
	//     textures.TryLoad(pineappleTexture, "pineapple");   // GLTexture member in TextureLibrary
}

// Draw the buildings. Each building goes on its own lot (see Lot.h).
void Scene::DrawBuildings()
{
	// EXAMPLE (SpongeBob's house):
	//
	//     Lot* lot = town.Find(LotName::SpongeBob);
	//     lot->BeginLocalSpace();            // (0,0,0) = middle of the plot, +Z = towards the road
	//         pineapple.Draw();
	//     lot->EndLocalSpace();
}

// Anything that is not a building: rocks, sea flowers, jellyfish, characters...
void Scene::DrawProps()
{
}
