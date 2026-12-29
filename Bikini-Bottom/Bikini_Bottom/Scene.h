// Scene.h
// The Scene owns every part of the world and decides the ORDER things are drawn.
// main.cpp only talks to this class:   scene.Init()   scene.Update()   scene.Draw()
//
//  Step 1 (done)  : environment  -> SeaFloor, RoadNetwork, Underwater, SunLight, Camera, empty plots
//  Step 2 (next)  : buildings    -> fill LoadAssets() and DrawBuildings() in Scene.cpp
//  Step 3 (later) : props/characters -> DrawProps();  sea port -> inside World::PORT_ZONE
//
// RULE FOR ALL DRAW FUNCTIONS: leave OpenGL the way you found it.
// (Texturing OFF, lighting ON, fog ON). If you enable something, disable it again.

#ifndef SCENE_H
#define SCENE_H

#include "Input.h"
#include "Camera.h"
#include "SunLight.h"
#include "Underwater.h"
#include "SeaFloor.h"
#include "Road.h"
#include "Lot.h"
#include "Textures.h"
#include "KrustyKrab.h"
#include "Port.h"		// [ADDED]
#include "AmusementPark.h"
#include "RocketLaunchPad.h"
#include "RockHouse.h"

class Scene
{
public:
	Scene();

	void Init();								// after the OpenGL window exists
	void Update(float dt, const Input& input);	// dt = seconds since the last frame
	void Draw();

	Camera& GetCamera() { return camera; }

private:
	// ----- hooks for the team (see Scene.cpp) -----
	void LoadAssets();							// load your .3ds models / textures here
	void DrawBuildings();						// draw houses on their lots here
	void DrawProps();						// draw anything else (rocks, jellyfish, ...)

	// ----- the environment -----
	Camera         camera;
	SunLight       sun;
	Underwater     water;
	SeaFloor       seaFloor;
	RoadNetwork    roads;
	TownLayout     town;
	TextureLibrary textures;

	// Restaurant - stage 1: local scaffold.
	KrustyKrab     krustyKrab;

	Port           port;		// [ADDED]
	AmusementPark  park;
	RocketLaunchPad rocket;
	RockHouse rockHouse;

	// ----- debug switch -----
	bool showPortZone;							// P key: orange area reserved for the sea port
};

#endif
