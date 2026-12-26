// KrabConfig.h - Dimensions in the restaurant's local coordinate system.
// +Y is up, +Z faces the road, and (0,0,0) is the lot centre.
#ifndef KRAB_CONFIG_H
#define KRAB_CONFIG_H

namespace Krab
{
    const float WIDTH = 20.0f;
    const float DEPTH = 15.0f;
    const float BASE_Y = 0.08f;
    const float FLOOR_THICKNESS = 0.22f;
    const float FLOOR_Y = BASE_Y + FLOOR_THICKNESS;

    const float WALL_HEIGHT = 5.4f; // from the finished floor
    const float ROOF_HEIGHT = 10.3f; // including the raised roof ribs
    const float POST_SIZE = 0.35f;
    const float BEAM_HEIGHT = 0.30f;

    const float ENTRY_WIDTH = 3.6f; // clear opening between the posts
    const float ENTRY_HEIGHT = 4.4f; // clear opening above floor

    // Stage 2: wall openings are shared with the future glass and frames.
    const float WALL_THICKNESS = 0.24f;
    const float WALL_TOP_Y = FLOOR_Y + WALL_HEIGHT;
    const float WALL_FILL_TOP_Y = WALL_TOP_Y - BEAM_HEIGHT;
    const float FRONT_PLANE_Z = DEPTH * 0.5f - POST_SIZE * 0.5f;
    const float SIDE_PLANE_X = WIDTH * 0.5f - POST_SIZE * 0.5f;

    const float FRONT_WINDOW_INNER_X = 2.45f;
    const float FRONT_WINDOW_OUTER_X = 8.95f;
    const float FRONT_WINDOW_BOTTOM_Y = FLOOR_Y + 1.0f;
    const float FRONT_WINDOW_TOP_Y = FLOOR_Y + 4.15f;

    const float SIDE_WINDOW_INNER_Z = 0.95f;
    const float SIDE_WINDOW_OUTER_Z = 6.35f;
    const float SIDE_WINDOW_BOTTOM_Y = FLOOR_Y + 0.95f;
    const float SIDE_WINDOW_TOP_Y = FLOOR_Y + 4.15f;

    // Elliptical roof cross-section in Y/Z, extruded along X.
    const float ROOF_OVERHANG_X = 0.25f;
    const float ROOF_RADIUS_Z = DEPTH * 0.5f + 0.18f;
    const float ROOF_SHELL_THICKNESS = 0.22f;
    const float RIB_RISE = 0.18f;
    const float RIB_RADIUS_ADD = 0.12f;
    const float ROOF_RISE = ROOF_HEIGHT - WALL_TOP_Y - RIB_RISE;
    const int ROOF_BOARDS = 24;
    const int ROOF_SEGMENTS_PER_BOARD = 3;

    // Furniture and partition positions, shared with the collision code.
    const float PARTITION_Z = -3.0f;
    const float PARTITION_TOP = 5.3f;
    const float STAFF_X = 7.55f;
    const float STAFF_WIDTH = 2.30f;
    const float STAFF_HEIGHT = 3.45f;
    const float SERVICE_HALF_WIDTH = 2.35f;
    const float SERVICE_BOTTOM = FLOOR_Y + 1.55f;
    const float SERVICE_TOP = FLOOR_Y + 3.45f;
    const float COUNTER_X = -0.4f;
    const float COUNTER_Z = -1.45f;
    const float COUNTER_WIDTH = 5.5f;
    const float COUNTER_DEPTH = 1.55f;
    const float COUNTER_HEIGHT = 1.55f;

    const float TABLE_X[4] = {-5.6f,5.6f,-5.6f,5.6f};
    const float TABLE_Z[4] = {4.45f,4.45f,0.12f,0.12f};
    const float TABLE_RADIUS = 1.03f;
    const float TABLE_HEIGHT = 1.43f;
    const float SEAT_DISTANCE = 1.62f;
    const float SEAT_RADIUS = 0.43f;
    const float SEAT_HEIGHT = 0.85f;
    const float EQUIPMENT_Z = -6.52f;
    const float EQUIPMENT_DEPTH = 1.44f;
    const float DOOR_THICKNESS = 0.12f;
    const float DOOR_Z = FRONT_PLANE_Z + 0.02f;
    const float DOOR_OPEN_ANGLE = 94.0f;
    // Freestanding shell sign: keep its footprint on the restaurant lot.
    const float SIGN_X = -11.15f;
    const float SIGN_Z = 9.00f;
    const float SIGN_HINGE_Y = 9.20f;
    const float SIGN_BASE_RADIUS = .55f;
    const float SIGN_POLE_RADIUS = .22f;
    const float PLAYER_RADIUS = 0.54f;
    const float PLAYER_VERTICAL_RADIUS = 0.47f;
}

#endif
