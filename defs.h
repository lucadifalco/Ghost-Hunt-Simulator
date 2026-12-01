#ifndef DEFS_H
#define DEFS_H

#include "common.h"
#include "tools.h"

/*
    Your definitions, structures and function declarations go in this file.

    test_bldg.c needs struct Building and the three declarations below, so keep
    them, with these names and parameters. Everything else is yours to design.
*/

typedef struct Room {
    int penis;
} Room;

typedef struct Suspect {
    int h; //placeholder
} Suspect;

/* A node in a SuspectList. */
typedef struct SuspectNode {
    Suspect* suspect;
    struct SuspectNode* next;
} SuspectNode;

/* A singly linked list of suspects, with head and tail. */
typedef struct SuspectList {
    SuspectNode* head;
    SuspectNode* tail;
} SuspectList;

typedef struct Building {
    Room roomArray[32]; /* max rooms specified in 2.2. ASK PROF*/
    int entry_room;
    uint16_t room_count;
    SuspectList caseFile;
    int device_count[5]; //five devices
} Building;

typedef struct Hunter {
    int penis;
} Hunter;

typedef struct Van {
    int num_devices[EVIDENCE_TYPE_COUNT];
    
} Van;

int  building_load(struct Building* building, const char* path);
void building_print(const struct Building* building);
void building_cleanup(struct Building* building);

#endif
