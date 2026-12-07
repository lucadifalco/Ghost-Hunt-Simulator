#include <stdio.h>

#include "defs.h"

/* A starting point: change this file however you like. */
int main(int argc, char* argv[])
{
    struct Config config;
    if (tools_parse_args(argc, argv, &config) != C_OK) return 1;
    

    // TODO: load the building, then the crew, then place the ghost.
    Building building;
    Ghost mimikyu;
    Van van;

    building.ghost = &mimikyu;

    building_load(&building, argv[1], &van);
    building_print(&building);
    hunter_create(&building, argv[2]);
    hunter_list_print(&(building.hunter_list));

    ghost_place(&building, &mimikyu);
    for (int i=0; i<100; ++i) {
        ghost_move(&building, &mimikyu);
        ghost_haunt(&building, &mimikyu);
    }
    building_cleanup(&building);
    // TODO: run the drill: sequential, or threaded with --threaded.
    // TODO: print the results.
    // TODO: clean up the building.
    return 0;
}
