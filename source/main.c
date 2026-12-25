
#include <nds.h>
#include <stdio.h>
#include "roads.h"
#include "buildings.h"
#include "vehicles.h"

#define GRID_WIDTH  32
#define GRID_HEIGHT 24

typedef enum
{
    TILE_EMPTY,
    TILE_ROAD,
    TILE_HOUSE,
    TILE_DESTINATION,
    TILE_TREE,
    TILE_WATER,
    TILE_MOUNTAIN
} TileType;

static TileType cityGrid[GRID_HEIGHT][GRID_WIDTH];

void clearGrid(void)
{
    for (int y = 0; y < GRID_HEIGHT; y++)
    {
        for (int x = 0; x < GRID_WIDTH; x++)
        {
            cityGrid[y][x] = TILE_EMPTY;
        }
    }
}

void setTile(int x, int y, TileType type)
{
    if (x < 0 || x >= GRID_WIDTH ||
        y < 0 || y >= GRID_HEIGHT)
        return;

    cityGrid[y][x] = type;
}

int countTiles(TileType type)
{
    int count = 0;

    for (int y = 0; y < GRID_HEIGHT; y++)
    {
        for (int x = 0; x < GRID_WIDTH; x++)
        {
            if (cityGrid[y][x] == type)
                count++;
        }
    }

    return count;
}

int main(void)
{
    consoleDemoInit();

    clearGrid();
    buildingsInit();
roadsInit();

    // Test the map
    setTile(5, 5, TILE_HOUSE);
    setTile(15, 10, TILE_DESTINATION);

    setTile(6, 5, TILE_ROAD);
    setTile(7, 5, TILE_ROAD);
    setTile(8, 5, TILE_ROAD);

    setTile(20, 15, TILE_TREE);
    setTile(21, 15, TILE_WATER);
    setTile(22, 15, TILE_MOUNTAIN);

    // Create buildings
    buildingAdd(5, 5, BUILDING_HOUSE,
                COLOR_RED, COLOR_RED);

    buildingAdd(15, 10, BUILDING_SQUARE,
                COLOR_RED, COLOR_RED);

    buildingAdd(20, 10, BUILDING_CIRCLE,
                COLOR_BLUE, COLOR_BLUE);

    buildingAdd(25, 10, BUILDING_DOUBLE,
                COLOR_GREEN, COLOR_YELLOW);
                vehiclesInit();
roadAdd(6, 5, ROAD_HORIZONTAL);
roadAdd(7, 5, ROAD_HORIZONTAL);
roadAdd(8, 5, ROAD_HORIZONTAL);
    Building* house = buildingGet(0);
    Building* square = buildingGet(1);
    Building* circle = buildingGet(2);
    Building* doubleBuilding = buildingGet(3);

    printf("MINI CITY\n");
    printf("====================\n\n");

    printf("GRID ENGINE\n");
    printf("Grid: %d x %d\n",
           GRID_WIDTH, GRID_HEIGHT);

    printf("Cells: %d\n",
           GRID_WIDTH * GRID_HEIGHT);

    printf("\nBUILDING SYSTEM\n");
    printf("Buildings: %d\n", buildingCount());

    if (house)
    {
        printf("\nHOUSE\n");
        printf("Position: %d,%d\n", house->x, house->y);
        printf("Cars: %d\n", house->carCount);
        printf("Color: RED\n");
    }

    if (square)
    {
        printf("\nSQUARE DESTINATION\n");
        printf("Pins limit: %d\n", square->pinLimit);
    }

    if (circle)
    {
        printf("\nCIRCLE DESTINATION\n");
        printf("Pins limit: %d\n", circle->pinLimit);
    }

    if (doubleBuilding)
    {
        printf("\nDOUBLE DESTINATION\n");
        printf("Colors: GREEN + YELLOW\n");
    }

    printf("\nMAP TEST\n");
    printf("Roads: %d\n", countTiles(TILE_ROAD));
    printf("Trees: %d\n", countTiles(TILE_TREE));
    printf("Water: %d\n", countTiles(TILE_WATER));
    printf("Mountains: %d\n", countTiles(TILE_MOUNTAIN));
printf("\nROAD ENGINE\n");
printf("Road tiles: %d\n", roadCount());

if (roadsConnect(6, 5, 7, 5))
    printf("Road connection: OK\n");
else
    printf("Road connection: FAILED\n");
    while (1)
{
    swiWaitForVBlank();

    scanKeys();

    vehiclesUpdate();
}

    return 0;
}
