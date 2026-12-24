
#ifndef BUILDINGS_H
#define BUILDINGS_H

#define MAX_BUILDINGS 64
#define HOUSE_CARS 2

typedef enum
{
    BUILDING_HOUSE,
    BUILDING_SQUARE,
    BUILDING_CIRCLE,
    BUILDING_DOUBLE
} BuildingType;

typedef enum
{
    COLOR_RED,
    COLOR_BLUE,
    COLOR_YELLOW,
    COLOR_GREEN,
    COLOR_PURPLE,
    COLOR_ORANGE
} BuildingColor;

typedef struct
{
    int x;
    int y;

    BuildingType type;

    BuildingColor color;
    BuildingColor secondColor;

    int carCount;
    int pins;
    int pinLimit;

    int active;
} Building;

void buildingsInit(void);

int buildingAdd(
    int x,
    int y,
    BuildingType type,
    BuildingColor color,
    BuildingColor secondColor
);

Building* buildingGet(int index);

int buildingCount(void);

int buildingGetPinLimit(BuildingType type);

#endif
