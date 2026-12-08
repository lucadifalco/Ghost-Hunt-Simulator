#include "defs.h"
#include <stdlib.h>

bool trail_has_room(Hunter* hunter, int room) {
    if (trail_is_empty(hunter)) {
        return false;
    }

    RoomNode* cur_node = hunter->trail.head;
    while (cur_node != NULL) {
        if (cur_node->room == room) {
            return true;
        }
        cur_node = cur_node->next;
    }
    return false;
}

int trail_append(Hunter* hunter, int room) {
    if (hunter == NULL) {
        return C_ERR_BAD_ARG;
    }

    RoomNode* new_node = (RoomNode*) malloc(sizeof(RoomNode));
    if (new_node==NULL) {
        return C_ERR_ALLOC;
    }
    new_node->room = room;
    new_node->next = NULL;

    if (hunter->trail.head == NULL) {
        hunter->trail.head = new_node;
        hunter->trail.tail = new_node;
    }
    else {
        hunter->trail.tail->next = new_node;
        hunter->trail.tail = new_node;
    }
    return C_OK;
}

int trail_pop(Hunter* hunter) {
    if (hunter == NULL) {
        return C_ERR_BAD_ARG;
    }
    
    if (trail_is_empty(hunter)) {
        return C_ERR_EMPTY;
    }

    if (hunter->trail.head == hunter->trail.tail) {
        int return_value = hunter->trail.head->room;
        free(hunter->trail.head);
        hunter->trail.head = NULL;
        hunter->trail.tail = NULL;
        return return_value;
    }

    RoomNode* cur_node = hunter->trail.head;
    while (cur_node->next != hunter->trail.tail) {
        cur_node = cur_node->next;
    }
    int return_value = cur_node->next->room;
    cur_node->next = NULL;
    free(hunter->trail.tail);
    hunter->trail.tail = cur_node;
    return return_value;
}

bool trail_is_empty(Hunter* hunter) {
    if (hunter == NULL) {
        return true;
    }

    if (hunter->trail.head == NULL) {
        return true;
    }
    return false;
}

int hunter_move(Building* building, Hunter* hunter, int room) { //takes care of trail looping
    if (building == NULL || hunter == NULL) {
        return C_ERR_BAD_ARG;
    }

    if (room == -1) { // choose the random room
        while (true) {
            room = tools_rand_int(0, building->room_count);
            if (building->room_array[hunter->room].connections[room]) {
                break;
            }
        }
    }

    if (room < 0 || room >= building->room_count ||
        !building->room_array[hunter->room].connections[room]) {
        return C_ERR_OUT_OF_RANGE;
    }
    
    if (!hunter->heading_back) {
        int status = trail_append(hunter, hunter->room);
        if (status != C_OK) {
            return status;
        }
    }
    else {
        trail_pop(hunter);
    }

    record_event(&hunter->recorder, REC_LEAVE, hunter->room, 0);

    building->room_array[hunter->room].hunter_count--;

    hunter->room = room;

    building->room_array[hunter->room].hunter_count++;

    record_event(&hunter->recorder, REC_ENTER, hunter->room, hunter->heading_back);

    if (hunter->room == building->entry_room) {
        while (!trail_is_empty(hunter)) {
            trail_pop(hunter);
        }
    }

    return C_OK;
}

int hunter_exit(Building* building, Hunter* hunter, enum ExitReason reason) {
    //clear breadcrumb trail to free memory
    while (!trail_is_empty(hunter)) {
        trail_pop(hunter);
    }
    hunter->exit_reason = reason;
    hunter->has_exited = true;
    --building->room_array[hunter->room].hunter_count;

    record_event(&hunter->recorder, REC_EXIT, hunter->room, reason);
    recorder_close(&hunter->recorder);
    return C_OK;
}

int hunter_turn(Building* building, Hunter* hunter) {
    if (building->room_array[hunter->room].has_ghost) { // fear rises if ghost is here
        ++hunter->fear;
    }
    
    if (hunter->turns_remaining == 0) { // dawn?
        hunter_exit(building, hunter, EXIT_DAWN);
        return C_OK;
    }
    else if (hunter->fear >= hunter->fear_limit) { // too scared?
        hunter_exit(building, hunter, EXIT_AFRAID);
        return C_OK;
    }

    // if at van (entry) and either has no device or has something to report
    if (hunter->room == building->entry_room && (hunter->device==0 || hunter->heading_back==true)) { 
        hunter->heading_back = false;
        
        //report what was found. if nothing was found, nothing changes
        building->van.case_board = building->van.case_board | hunter->evidence;
        record_event(&hunter->recorder, REC_REPORT, hunter->room, hunter->evidence);
        hunter->evidence = EV_NONE;

        //solved?
        enum GhostType identified;
        if (evidence_identifies_ghost(building->van.case_board, &identified) && identified == building->ghost->type) {
            hunter_exit(building, hunter, EXIT_EVIDENCE);
            return C_OK;
        }

        // swap: return its device
        if (hunter->device != EV_NONE) {
            record_event(&hunter->recorder, REC_RETURN, hunter->room, hunter->device);
            ++building->van.num_devices[evidence_index(hunter->device)];
        }
        hunter->device = EV_NONE;

        //swap: try to take another device
        if (building->van.num_devices[0] +            
        building->van.num_devices[1] +
        building->van.num_devices[2] +
        building->van.num_devices[3] +
        building->van.num_devices[4] > 0) {
            while (true) {
                int index = tools_rand_int(0,5);
                if (building->van.num_devices[index]>0) {
                    hunter->device = 1<<index;
                    --building->van.num_devices[index];
                    record_event(&hunter->recorder, REC_CHECKOUT, hunter->room, hunter->device);
                    break;
                }
            }
        }
    }

    // holding a device?
    if (hunter->device != EV_NONE) {
        if (!hunter->heading_back) {
            record_event(&hunter->recorder, REC_READ,
                        hunter->room, hunter->device);

            hunter->evidence = hunter->device &
                building->room_array[hunter->room].evidence;

            if (hunter->evidence != EV_NONE) {
                building->room_array[hunter->room].evidence &= ~hunter->evidence;

                record_event(&hunter->recorder, REC_FOUND,
                            hunter->room, hunter->evidence);

                hunter->heading_back = true;
            }
        }

        if (!hunter->heading_back) {
            hunter_move(building, hunter, -1);
        }
        else if (!trail_is_empty(hunter)) {
            hunter_move(building, hunter, hunter->trail.tail->room);
        }
    }

    --hunter->turns_remaining;
    record_end_turn(&hunter->recorder);
    return C_OK;
}