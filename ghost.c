#include "defs.h"
#include <stdio.h>

#define GHOST_HAUNT_CHANCE 3
#define GHOST_MOVE_CHANCE 4
#define GHOST_ACTION_RANGE 10


int ghost_place(Building* building, Ghost* ghost) {
    if (building == NULL || ghost == NULL) {
        return C_ERR_BAD_ARG;
    }

    if (building->room_count <= 1 ||
        building->room_count > BLDG_MAX_ROOMS) {
        return C_ERR_OUT_OF_RANGE;
    }

    // Choose a random ghost type
    ghost->type = ghost_random();

    // Place the ghost in a random room (not entry)
    do {
        ghost->room = tools_rand_int(0, building->room_count);
    } while (ghost->room == building->entry_room);

    // Initialize the ghost's turn budget.
    ghost->turns_remaining = 100;

    // Mark the room as occupied by the ghost.
    building->room_array[ghost->room].has_ghost = true;

    if (recorder_open(&ghost->recorder, ENTITY_GHOST, 0) != C_OK) {
        return C_ERR_IO;
    }

    record_event(&ghost->recorder, REC_INIT, ghost->room, ghost->type);

    return C_OK;
}


int ghost_move(Building* building, Ghost* ghost) {
    if (building == NULL || ghost == NULL) {
        return C_ERR_BAD_ARG;
    }
    if (ghost->room >= building->room_count) {
        return C_ERR_OUT_OF_RANGE;
    }

    // The ghost cannot leave a room containing hunters
    if (building->room_array[ghost->room].hunter_count > 0) {
        return C_OK;
    }

    // Find a random connected room
    while (true) {
        int index = tools_rand_int(0, building->room_count);

        if (building->room_array[ghost->room].connections[index]) {
            // Remove the ghost from its current room
            building->room_array[ghost->room].has_ghost = false;
            record_event(&ghost->recorder, REC_LEAVE, ghost->room, 0);
            // Place the ghost in the new room
            building->room_array[index].has_ghost = true;
            ghost->room = index;
            record_event(&ghost->recorder, REC_ENTER, ghost->room, 0);
            break;
        }
    }

    return C_OK;
}


int ghost_haunt(Building* building, Ghost* ghost) {
    if (building == NULL || ghost == NULL) {
        return C_ERR_BAD_ARG;
    }

    if (ghost->room >= building->room_count) {
        return C_ERR_OUT_OF_RANGE;
    }

    enum EvidenceType evidence;

    // Randomly select evidence belonging to this ghost
    do {
        int index = tools_rand_int(0, EVIDENCE_TYPE_COUNT);
        evidence = evidence_from_index(index);

    } while ((ghost->type & evidence) == 0);

    // Leave the evidence in the current room
    building->room_array[ghost->room].evidence |= evidence;

    record_event(&ghost->recorder, REC_HAUNT, ghost->room, evidence);

    return C_OK;
}


int ghost_turn(Building* building, Ghost* ghost) {
    if (building == NULL || ghost == NULL) {
        return C_ERR_BAD_ARG;
    }

    if (ghost->room >= building->room_count) {
        return C_ERR_OUT_OF_RANGE;
    }

    // Check whether dawn has arrived
    if (ghost->turns_remaining <= 0) {
        building->room_array[ghost->room].has_ghost = false;
        return C_OK;
    }

    // Randomly determine the ghost's action
    int action = tools_rand_int(0, GHOST_ACTION_RANGE);

    int result = C_OK;

    if (action < GHOST_HAUNT_CHANCE) {
        // 30% chance to haunt
        result = ghost_haunt(building, ghost);
        record_end_turn(&ghost->recorder);
    }
    else if (action < GHOST_HAUNT_CHANCE + GHOST_MOVE_CHANCE) {
        // 40% chance to move
        result = ghost_move(building, ghost);
        record_end_turn(&ghost->recorder);
    }
    // Otherwise, the ghost idles (30%)
    else {
        record_end_turn(&ghost->recorder);
    }

    if (result != C_OK) {
        return result;
    }

    // Consume one turn.
    --ghost->turns_remaining;

    // Exit when the turn budget runs out.
    if (ghost->turns_remaining == 0) {
        building->room_array[ghost->room].has_ghost = false;
        record_event(&ghost->recorder, REC_EXIT, ghost->room, 0);
        recorder_close(&ghost->recorder);
    }

    return C_OK;
}