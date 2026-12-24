
#ifndef ROADS_H
#define ROADS_H

#define MAX_ROAD_TILES 768

typedef enum
{
    ROAD_HORIZONTAL,
    ROAD_VERTICAL,
    ROAD_DIAGONAL_NE,
    ROAD_DIAGONAL_NW
} RoadDirection;

typedef struct
{
    int x;
    int y;

    RoadDirection direction;

    int active;
} RoadTile;

void roadsInit(void);

int roadAdd(int x, int y, RoadDirection direction);

int roadRemove(int x, int y);

int roadExists(int x, int y);

RoadTile* roadGet(int index);

int roadCount(void);

int roadsConnect(int x1, int y1, int x2, int y2);

#endif
