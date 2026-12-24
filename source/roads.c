#include "roads.h"

#define GRID_WIDTH  32
#define GRID_HEIGHT 24

static RoadTile roadTiles[MAX_ROAD_TILES];
static int totalRoads = 0;

void roadsInit(void)
{
    totalRoads = 0;

    for (int i = 0; i < MAX_ROAD_TILES; i++)
    {
        roadTiles[i].active = 0;
    }
}

int roadExists(int x, int y)
{
    for (int i = 0; i < totalRoads; i++)
    {
        if (roadTiles[i].active &&
            roadTiles[i].x == x &&
            roadTiles[i].y == y)
        {
            return 1;
        }
    }

    return 0;
}

int roadAdd(int x, int y, RoadDirection direction)
{
    if (x < 0 || x >= GRID_WIDTH ||
        y < 0 || y >= GRID_HEIGHT)
        return -1;

    if (roadExists(x, y))
        return -1;

    if (totalRoads >= MAX_ROAD_TILES)
        return -1;

    int index = totalRoads;

    roadTiles[index].x = x;
    roadTiles[index].y = y;
    roadTiles[index].direction = direction;
    roadTiles[index].active = 1;

    totalRoads++;

    return index;
}

int roadRemove(int x, int y)
{
    for (int i = 0; i < totalRoads; i++)
    {
        if (roadTiles[i].active &&
            roadTiles[i].x == x &&
            roadTiles[i].y == y)
        {
            roadTiles[i].active = 0;
            return 1;
        }
    }

    return 0;
}

RoadTile* roadGet(int index)
{
    if (index < 0 || index >= totalRoads)
        return 0;

    if (!roadTiles[index].active)
        return 0;

    return &roadTiles[index];
}

int roadCount(void)
{
    int count = 0;

    for (int i = 0; i < totalRoads; i++)
    {
        if (roadTiles[i].active)
            count++;
    }

    return count;
}

int roadsConnect(int x1, int y1, int x2, int y2)
{
    int dx = x2 - x1;
    int dy = y2 - y1;

    if (dx < -1 || dx > 1 ||
        dy < -1 || dy > 1)
        return 0;

    if (dx == 0 && dy == 0)
        return 0;

    if (roadExists(x1, y1) && roadExists(x2, y2))
        return 1;

    return 0;
}