
#include "vehicles.h"

#define GRID_WIDTH  32
#define GRID_HEIGHT 24
#define GRID_CELLS (GRID_WIDTH * GRID_HEIGHT)
#define VEHICLE_MOVE_DELAY 8

static Vehicle vehicles[MAX_CARS];
static int totalVehicles = 0;
static int updateTimer = 0;

/* Check whether a road tile is next to a building. */
static int roadNearBuilding(int x, int y, Building* building)
{
    int dx = x - building->x;
    int dy = y - building->y;

    return (dx >= -1 && dx <= 1 &&
            dy >= -1 && dy <= 1 &&
            (dx != 0 || dy != 0));
}

/* Check whether a destination accepts this car's color. */
static int destinationMatches(
    Building* destination,
    BuildingColor color)
{
    if (destination->type == BUILDING_SQUARE ||
        destination->type == BUILDING_CIRCLE)
    {
        return destination->color == color;
    }

    if (destination->type == BUILDING_DOUBLE)
    {
        return destination->color == color ||
               destination->secondColor == color;
    }

    return 0;
}

/* Find the shortest available road path between buildings. */
static int findPath(
    Building* start,
    Building* target,
    unsigned short* outputPath,
    int* outputLength,
    int* outputCost)
{
    int distance[GRID_CELLS];
    int previous[GRID_CELLS];
    int visited[GRID_CELLS];

    *outputLength = 0;
    *outputCost = 0;

    for (int i = 0; i < GRID_CELLS; i++)
    {
        distance[i] = 1000000;
        previous[i] = -1;
        visited[i] = 0;
    }

    /* Start from every road next to the starting building. */
    for (int y = 0; y < GRID_HEIGHT; y++)
    {
        for (int x = 0; x < GRID_WIDTH; x++)
        {
            if (roadExists(x, y) &&
                roadNearBuilding(x, y, start))
            {
                int index = y * GRID_WIDTH + x;
                distance[index] = 0;
            }
        }
    }

    int endIndex = -1;

    const int dx[8] = { 1, -1, 0, 0, 1, -1, 1, -1 };
    const int dy[8] = { 0, 0, 1, -1, 1, 1, -1, -1 };

    for (int step = 0; step < GRID_CELLS; step++)
    {
        int current = -1;
        int bestDistance = 1000000;

        for (int i = 0; i < GRID_CELLS; i++)
        {
            if (!visited[i] && distance[i] < bestDistance)
            {
                bestDistance = distance[i];
                current = i;
            }
        }

        if (current == -1)
            break;

        visited[current] = 1;

        int x = current % GRID_WIDTH;
        int y = current / GRID_WIDTH;

        if (roadNearBuilding(x, y, target))
        {
            endIndex = current;
            break;
        }

        for (int d = 0; d < 8; d++)
        {
            int nx = x + dx[d];
            int ny = y + dy[d];

            if (nx < 0 || nx >= GRID_WIDTH ||
                ny < 0 || ny >= GRID_HEIGHT)
                continue;

            if (!roadExists(nx, ny))
                continue;

            if (!roadsConnect(x, y, nx, ny))
                continue;

            int next = ny * GRID_WIDTH + nx;
            int cost = (dx[d] != 0 && dy[d] != 0) ? 14 : 10;
            int newDistance = distance[current] + cost;

            if (newDistance < distance[next])
            {
                distance[next] = newDistance;
                previous[next] = current;
            }
        }
    }

    if (endIndex == -1)
        return 0;

    /* Reconstruct the path backwards. */
    unsigned short reversePath[MAX_VEHICLE_PATH];
    int length = 0;
    int current = endIndex;

    while (current != -1 && length < MAX_VEHICLE_PATH)
    {
        reversePath[length++] = (unsigned short)current;
        current = previous[current];
    }

    for (int i = 0; i < length; i++)
    {
        outputPath[i] = reversePath[length - 1 - i];
    }

    *outputLength = length;
    *outputCost = distance[endIndex];

    return 1;
}

/* Send an idle car to the nearest matching destination. */
static void vehicleDispatch(Vehicle* vehicle)
{
    Building* home = buildingGet(vehicle->homeIndex);

    if (!home)
        return;

    int bestDestination = -1;
    int bestCost = 1000000;
    int bestLength = 0;

    unsigned short bestPath[MAX_VEHICLE_PATH];
    unsigned short testPath[MAX_VEHICLE_PATH];

    int buildingTotal = buildingCount();

    for (int i = 0; i < buildingTotal; i++)
    {
        Building* destination = buildingGet(i);

        if (!destination || i == vehicle->homeIndex)
            continue;

        if (destination->type == BUILDING_HOUSE)
            continue;

        if (!destinationMatches(destination, vehicle->color))
            continue;

        /* Square and circle destinations have pin limits. */
        if (destination->pinLimit > 0 &&
            destination->pins >= destination->pinLimit)
            continue;

        int pathLength = 0;
        int pathCost = 0;

        if (!findPath(
            home,
            destination,
            testPath,
            &pathLength,
            &pathCost))
            continue;

        if (pathCost < bestCost)
        {
            bestCost = pathCost;
            bestDestination = i;
            bestLength = pathLength;

            for (int p = 0; p < pathLength; p++)
                bestPath[p] = testPath[p];
        }
    }

    if (bestDestination == -1)
        return;

    Building* destination = buildingGet(bestDestination);

    if (!destination)
        return;

    /* Reserve a pin before departure. */
    destination->pins++;

    vehicle->destinationIndex = bestDestination;
    vehicle->pathLength = bestLength;
    vehicle->pathPosition = 0;
    vehicle->state = VEHICLE_OUTBOUND;

    for (int i = 0; i < bestLength; i++)
        vehicle->path[i] = bestPath[i];
}

/* Prepare the cars belonging to every house. */
void vehiclesInit(void)
{
    totalVehicles = 0;
    updateTimer = 0;

    for (int i = 0; i < MAX_CARS; i++)
        vehicles[i].active = 0;

    for (int i = 0; i < buildingCount(); i++)
    {
        Building* building = buildingGet(i);

        if (!building || building->type != BUILDING_HOUSE)
            continue;

        for (int c = 0; c < building->carCount; c++)
        {
            if (totalVehicles >= MAX_CARS)
                return;

            Vehicle* vehicle = &vehicles[totalVehicles];

            vehicle->x = building->x;
            vehicle->y = building->y;
            vehicle->homeIndex = i;
            vehicle->destinationIndex = -1;
            vehicle->color = building->color;
            vehicle->state = VEHICLE_IDLE;
            vehicle->pathLength = 0;
            vehicle->pathPosition = 0;
            vehicle->active = 1;

            totalVehicles++;
        }
    }
}

/* Update all vehicles. Call this repeatedly from the game loop. */
void vehiclesUpdate(void)
{
    updateTimer++;

    if (updateTimer < VEHICLE_MOVE_DELAY)
        return;

    updateTimer = 0;

    for (int i = 0; i < totalVehicles; i++)
    {
        Vehicle* vehicle = &vehicles[i];

        if (!vehicle->active)
            continue;

        if (vehicle->state == VEHICLE_IDLE)
        {
            vehicleDispatch(vehicle);
            continue;
        }

        if (vehicle->state == VEHICLE_OUTBOUND)
        {
            if (vehicle->pathPosition < vehicle->pathLength)
            {
                int position = vehicle->path[vehicle->pathPosition++];

                vehicle->x = position % GRID_WIDTH;
                vehicle->y = position / GRID_WIDTH;
            }
            else
            {
                Building* destination =
                    buildingGet(vehicle->destinationIndex);

                /* Release the reserved pin upon arrival. */
                if (destination && destination->pins > 0)
                    destination->pins--;

                vehicle->state = VEHICLE_RETURNING;
                vehicle->pathLength = 0;
                vehicle->pathPosition = 0;
            }
        }
        else if (vehicle->state == VEHICLE_RETURNING)
        {
            Building* destination =
                buildingGet(vehicle->destinationIndex);

            Building* home =
                buildingGet(vehicle->homeIndex);

            if (!destination || !home)
            {
                vehicle->state = VEHICLE_IDLE;
                vehicle->destinationIndex = -1;
                continue;
            }

            /* Find the return route if it has not been found yet. */
            if (vehicle->pathLength == 0)
            {
                int cost = 0;

                if (!findPath(
                    destination,
                    home,
                    vehicle->path,
                    &vehicle->pathLength,
                    &cost))
                    continue;
            }

            if (vehicle->pathPosition < vehicle->pathLength)
            {
                int position = vehicle->path[vehicle->pathPosition++];

                vehicle->x = position % GRID_WIDTH;
                vehicle->y = position / GRID_WIDTH;
            }
            else
            {
                vehicle->x = home->x;
                vehicle->y = home->y;

                vehicle->state = VEHICLE_IDLE;
                vehicle->destinationIndex = -1;
                vehicle->pathLength = 0;
                vehicle->pathPosition = 0;
            }
        }
    }
}

int vehicleCount(void)
{
    return totalVehicles;
}

Vehicle* vehicleGet(int index)
{
    if (index < 0 || index >= totalVehicles)
        return 0;

    if (!vehicles[index].active)
        return 0;

    return &vehicles[index];
}
