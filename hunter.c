# include "defs.h"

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

    // if trail already contains this room
    if (trail_has_room(hunter, room)) {
        while (hunter->trail.tail->room != room) {
            trail_pop(hunter);
        }
        return C_OK;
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
    int return_value = cur_node->room;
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

int hunter_move(Building* building, Hunter* hunter, int room) {
    if (building == NULL || hunter == NULL) {
        return C_ERR_BAD_ARG;
    }

    if (room != NULL) { // if moving to a specific room
        if (!(building->room_array[hunter->room].connections[room])) {
            return C_ERR_OUT_OF_RANGE;
        }
        printf("%s moving from %s to %s\n", hunter->name, building->room_array[hunter->room], building->room_array[room]);
        building->room_array[room].hunter_count = building->room_array[room].hunter_count - 1;
        hunter->room = room;
        building->room_array[room].hunter_count =  building->room_array[room].hunter_count +1;
    }

    while (true) {
        int index = tools_rand_int(0,31);
        if (building->room_array[hunter->room].connections[index]) {
            printf("%s moving from %s to %s\n", hunter->name, building->room_array[hunter->room].name, building->room_array[index].name);
            building->room_array[hunter->room].hunter_count = building->room_array[hunter->room].hunter_count - 1;
            building->room_array[index].hunter_count = building->room_array[index].hunter_count + 1;
            hunter->room = index;

            break;
        }
    }

    return trail_append(hunter, hunter->room);
}

int hunter_turn(Building* building, Hunter* hunter) {
    if (building->room_array[hunter->room].has_ghost) { // fear rises if ghost is here
        ++hunter->fear;
    }

    if (hunter->fear >= hunter->fear_limit) { // hunter is too scared, exits
        //go through the breadcrumb trail and free every node
        RoomNode* cur_node = hunter->trail.head;
        RoomNode* prev_node;
        while (cur_node != NULL) {
            prev_node = cur_node;
            cur_node = cur_node->next;
            free(prev_node);
        }
        building->room_array[hunter->room].hunter_count = building->room_array[hunter->room].hunter_count -1;
        hunter
        return C_OK;
    }

    if (hunter->room == building->entry_room && (hunter->device = 0 || hunter->heading_back)) { // at the van?
        building->van.case_board = building->van.case_board | hunter->evidence;
        if (evidence_identifies_ghost(building->van.case_board, building->ghost->type)) {
            hunter->turns_remaining = 0;
            return C_OK;
        }
    }
    
    if (building->ghost->turns_remaining < 1) {
        while (!trail_is_empty(hunter)) {
            hunter_move(building, hunter, trail_pop(hunter));
        }
        // put function to exit the building from the entrance to the van
    }


    
    


    return C_ERR_NOT_IMPLEMENTED;
}