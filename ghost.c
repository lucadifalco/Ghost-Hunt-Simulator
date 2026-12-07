#include "defs.h"


int ghost_place(Building* building, Ghost* ghost) {
    if (building==NULL || ghost==NULL) {
        return C_ERR_BAD_ARG;
    }
    
    ghost->type = ghost_random();

    while (true) {
        ghost->room = tools_rand_int(0, building->room_count-1);
        if (ghost->room != building->entry_room) {
            break;
        }
    }
    
    building->room_array[ghost->room].has_ghost = true;
    printf("Ghost has been placed in %s\n", building->room_array[ghost->room].name);

    return C_ERR_NOT_IMPLEMENTED;
}

int ghost_move(Building* building, Ghost* ghost) {
    if (building==NULL || ghost==NULL) {
        return C_ERR_BAD_ARG;
    }

    if (building->room_array[ghost->room].hunter_count > 0) {
        return C_OK;
    }

    while (true) {
        int index = tools_rand_int(0, 31);
        if (building->room_array[ghost->room].connections[index]) {
            printf("Ghost moving from %s to %s\n", building->room_array[ghost->room].name, building->room_array[index].name);
            building->room_array[ghost->room].has_ghost = false;
            building->room_array[index].has_ghost = true;
            ghost->room = index;

            break;
        }
    }

    return C_OK;
}

int ghost_haunt(Building* building, Ghost* ghost) {
    if (building==NULL || ghost==NULL) {
        return C_ERR_BAD_ARG;
    }
    
    while (true) {
        int shift = 1 << tools_rand_int(0,7);
        if ((shift & ghost->type) > 0) { // get random evidence bit
            printf("Ghost left evidence of type %s in %s\n", evidence_to_string(shift), building->room_array[ghost->room].name);
            building->room_array[ghost->room].evidence = building->room_array[ghost->room].evidence | shift; // leave evidence bit
            break;
        }
    }

    return C_OK;
}