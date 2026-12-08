#include "defs.h"
#include <string.h>
#include <stdlib.h>

int  building_load(struct Building* building, const char* path) {
    FILE* fd;
    // open file in read binary mode ("rb")
    fd = fopen(path, "rb");
    if (!fd) {
        return C_ERR_IO;
    }

    /* --- HEADER READING --- */

    // check if the file is valid (i.e. starts with BLDG)
    char header[16];

    fread(header, sizeof(header), 1, fd);
    if (strncmp(header, "BLDG", 4) != 0) {
        fclose(fd);
        return C_ERR_BAD_INPUT;
    }

    // extract necessary info
    building->entry_room = header[5];
    building->room_count = (header[6] | (header[7] << 8));
    if (building->room_count>32 || building->room_count<=0 || building->entry_room>=building->room_count) {
        fclose(fd);
        return C_ERR_BAD_INPUT;
    }

    for (int i=0; i<=4; ++i) {
        building->van.num_devices[i] = header[i+8];
    }

    building->van.case_board = EV_NONE;

    for (int b=0; b<building->room_count; ++b) {
        fread(&((building->room_array[b]).name), 24, 1, fd);
        building->room_array[b].name[24] = '\0';
        building->room_array[b].index = b;
        building->room_array[b].evidence = 0;
        building->room_array[b].has_ghost = false;
        building->room_array[b].hunter_count = 0;
        building->room_array[b].van_ptr = NULL;

        uint32_t connection_field;
        fread(&connection_field, sizeof(uint32_t), 1, fd); //read connections field
        for (int i = 0; i < 32; ++i) {
            if ((connection_field & (1 << i)) != 0) {
                building->room_array[b].connections[i] = 1;
            }
            else {
                building->room_array[b].connections[i] = 0;
            }
        }
    }
    building->room_array[building->entry_room].van_ptr = &building->van;
    // close the file
    fclose(fd);

    return C_OK;
}


void building_print(const struct Building* building) {
    printf("Building: %d rooms, entry: ", building->room_count);
    printf("%s\n", building->room_array[building->entry_room].name);

    bool hasPrinted = false;
    for (int i=0; i<building->room_count; ++i) {
        printf("[%d] %s -> ", i, building->room_array[i].name);
        for (int j=0; j<32; ++j) {
            if (building->room_array[i].connections[j]==1) {
                if (hasPrinted) {
                    printf(", ");
                }
                printf("%s", building->room_array[j].name);
                hasPrinted = true;
            }
        }
        hasPrinted = false;
        printf("\n");
    }
}

void building_cleanup(struct Building* building) {
    if (building == NULL) {
        return;
    }

    HunterNode* current = building->hunter_list.head;

    while (current != NULL) {
        HunterNode* next = current->next;
        free(current->hunter);
        free(current);
        current = next;
    }

    building->hunter_list.head = NULL;
    building->hunter_list.tail = NULL;
}

int hunter_create(struct Building* building, const char* path) {
    FILE* fd;
    // open file in read binary mode ("rb")
    fd = fopen(path, "rb");
    if (!fd) {
        return C_ERR_IO;
    }

    building->hunter_list.head = NULL;
    building->hunter_list.tail = NULL;

    char name[25];
    int hunter_id = 0;

    while (fread(name, 24, 1, fd) != 0) {
        Hunter* new_hunter = (Hunter*) malloc(sizeof(Hunter));
        if (new_hunter == NULL) {
            return C_ERR_ALLOC;
        }
        strncpy(new_hunter->name, name, 24);
        new_hunter->device = 0;
        new_hunter->evidence = 0;
        new_hunter->fear = 0;
        new_hunter->heading_back = false;
        new_hunter->room = building->entry_room;
        new_hunter->turns_remaining = 100;
        new_hunter->has_exited = false;
        new_hunter->trail.head = NULL;
        new_hunter->trail.tail = NULL;

        hunter_append(building, new_hunter);

        if (recorder_open(&new_hunter->recorder, ENTITY_HUNTER, hunter_id) != C_OK) {
            fclose(fd);
            return C_ERR_IO;
        }
        record_event(&new_hunter->recorder, REC_INIT, new_hunter->room, 0);
        hunter_id++;
    }
    fclose(fd);
    return C_OK;
}

int hunter_append(Building* building, Hunter* hunter) {
    HunterNode* new_node = (HunterNode*) malloc(sizeof(HunterNode));
    if (new_node==NULL) {
        return C_ERR_ALLOC;
    }
    new_node->hunter = hunter;
    new_node->next = NULL;

    if (building->hunter_list.head == NULL) {
        building->hunter_list.head = new_node;
        building->hunter_list.tail = new_node;
    }
    else {
        building->hunter_list.tail->next = new_node;
        building->hunter_list.tail = new_node;
    }
    return C_OK;
}

void hunter_list_print(HunterList* list) {
    HunterNode* curNode = list->head;
    while (curNode!=NULL) {
        printf("%s -> ", curNode->hunter->name);
        curNode = curNode->next;
    }
    printf("NULL\n");
}