#ifndef VEHICLES_H
#define VEHICLES_H

#include "buildings.h"
#include "roads.h"

#define MAX_CARS (MAX_BUILDINGS * HOUSE_CARS)
#define MAX_VEHICLE_PATH MAX_ROAD_TILES

typedef enum
{
    VEHICLE_IDLE,
    VEHICLE_OUTBOUND,
    VEHICLE_RETURNING
} VehicleState;

typedef struct
{
    int x;
    int y;

    int homeIndex;
    int destinationIndex;

    BuildingColor color;

    VehicleState state;

    unsigned short path[MAX_VEHICLE_PATH];
    int pathLength;
    int pathPosition;

    int active;
} Vehicle;

void vehiclesInit(void);

void vehiclesUpdate(void);

int vehicleCount(void);

Vehicle* vehicleGet(int index);

#endif