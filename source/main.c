
#include <nds.h>
#include <stdio.h>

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

TileType getTile(int x, int y)
{
    if (x < 0 || x >= GRID_WIDTH ||
        y < 0 || y >= GRID_HEIGHT)
        return TILE_EMPTY;

    return cityGrid[y][x];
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

    // Test buildings and roads
    setTile(5, 5, TILE_HOUSE);
    setTile(15, 10, TILE_DESTINATION);
    setTile(6, 5, TILE_ROAD);
    setTile(7, 5, TILE_ROAD);
    setTile(8, 5, TILE_ROAD);
    setTile(20, 15, TILE_TREE);
    setTile(21, 15, TILE_WATER);
    setTile(22, 15, TILE_MOUNTAIN);

    printf("MINI CITY\n");
    printf("====================\n\n");

    printf("GRID ENGINE TEST\n\n");

    printf("Grid: %d x %d\n",
           GRID_WIDTH, GRID_HEIGHT);

    printf("Total cells: %d\n",
           GRID_WIDTH * GRID_HEIGHT);

    printf("\nBUILDINGS\n");
    printf("Houses: %d\n",
           countTiles(TILE_HOUSE));

    printf("Destinations: %d\n",
           countTiles(TILE_DESTINATION));

    printf("\nENVIRONMENT\n");
    printf("Roads: %d\n",
           countTiles(TILE_ROAD));

    printf("Trees: %d\n",
           countTiles(TILE_TREE));

    printf("Water: %d\n",
           countTiles(TILE_WATER));

    printf("Mountains: %d\n",
           countTiles(TILE_MOUNTAIN));

    while (1)
    {
        swiWaitForVBlank();
    }

    return 0;
}
