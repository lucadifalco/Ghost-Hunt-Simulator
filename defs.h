#ifndef DEFS_H
#define DEFS_H

#include "common.h"
#include "tools.h"
#include <stdbool.h>

/*
    Your definitions, structures and function declarations go in this file.

    test_bldg.c needs struct Building and the three declarations below, so keep
    them, with these names and parameters. Everything else is yours to design.
*/

typedef struct Van {
    int num_devices[EVIDENCE_TYPE_COUNT];
    enum EvidenceType case_board;
} Van;

typedef struct Room {
    char name[25];
    Van* van_ptr;
    uint8_t index;
    bool connections[32];
    int hunter_count;
    enum EvidenceType evidence;
    bool has_ghost;
} Room;

typedef struct RoomNode {
    int room;
    struct RoomNode* next;
} RoomNode;

typedef struct Trail {
    RoomNode* head;
    RoomNode* tail;
} Trail;

typedef struct Hunter {
    char name[25];
    uint8_t room;
    int turns_remaining;
    struct Recorder recorder;
    enum EvidenceType device;
    enum EvidenceType evidence;
    int fear;
    int fear_limit;
    Trail trail;
    bool heading_back;
    bool has_exited;
    enum ExitReason exit_reason;
} Hunter;

/* A node in a HunterList. */
typedef struct HunterNode {
    Hunter* hunter;
    struct HunterNode* next;
} HunterNode;

/* A singly linked list of hunters, with head and tail. */
typedef struct HunterList {
    HunterNode* head;
    HunterNode* tail;
} HunterList;

typedef struct Ghost {
    enum GhostType type;
    uint8_t room;
    int turns_remaining;
    struct Recorder recorder;
} Ghost;

typedef struct Building {
    Room room_array[32]; /* max rooms specified in 2.2. ASK PROF*/
    int entry_room;
    Van van;
    uint16_t room_count;
    HunterList hunter_list;
    int device_count[5]; //five devices
    Ghost* ghost;
} Building;


int  building_load(struct Building* building, const char* path);
void building_print(const struct Building* building);
void building_cleanup(struct Building* building);

int hunter_create(struct Building* building, const char* path);
int hunter_append(Building* building, Hunter* hunter);
void hunter_list_print(HunterList* list);
int hunter_exit(Building* building, Hunter* hunter, enum ExitReason reason);

int ghost_place(Building* building, Ghost* ghost);
int ghost_turn(Building* building, Ghost* ghost);
int ghost_haunt(Building* building, Ghost* ghost);
int ghost_move(Building* building, Ghost* ghost);

int hunter_move(Building* building, Hunter* hunter, int room);
int hunter_turn(Building* building, Hunter* hunter);

int trail_append(Hunter* hunter, int room);
int trail_pop(Hunter* hunter);
bool trail_has_room(Hunter* hunter, int room);
bool trail_is_empty(Hunter* hunter);

int van_init(Van* van);

#endif
