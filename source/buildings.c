
#include "buildings.h"

static Building buildings[MAX_BUILDINGS];
static int totalBuildings = 0;

void buildingsInit(void)
{
    totalBuildings = 0;

    for (int i = 0; i < MAX_BUILDINGS; i++)
    {
        buildings[i].active = 0;
        buildings[i].carCount = 0;
        buildings[i].pins = 0;
    }
}

int buildingGetPinLimit(BuildingType type)
{
    switch (type)
    {
        case BUILDING_SQUARE:
            return 7;

        case BUILDING_CIRCLE:
            return 10;

        case BUILDING_DOUBLE:
            return 0;

        default:
            return 0;
    }
}

int buildingAdd(
    int x,
    int y,
    BuildingType type,
    BuildingColor color,
    BuildingColor secondColor)
{
    if (totalBuildings >= MAX_BUILDINGS)
        return -1;

    int index = totalBuildings;

    buildings[index].x = x;
    buildings[index].y = y;
    buildings[index].type = type;
    buildings[index].color = color;
    buildings[index].secondColor = secondColor;

    buildings[index].carCount =
        (type == BUILDING_HOUSE) ? HOUSE_CARS : 0;

    buildings[index].pins = 0;
    buildings[index].pinLimit = buildingGetPinLimit(type);
    buildings[index].active = 1;

    totalBuildings++;

    return index;
}

Building* buildingGet(int index)
{
    if (index < 0 || index >= totalBuildings)
        return 0;

    if (!buildings[index].active)
        return 0;

    return &buildings[index];
}

int buildingCount(void)
{
    return totalBuildings;
}
