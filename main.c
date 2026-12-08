#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#include "defs.h"

static bool all_hunters_exited(Building* building) {
    HunterNode* current = building->hunter_list.head;

    while (current != NULL) {
        if (!current->hunter->has_exited) {
            return false;
        }
        current = current->next;
    }

    return true;
}

int main(int argc, char* argv[]) {
    struct Config config;

    if (tools_parse_args(argc, argv, &config) != C_OK) {
        return 1;
    }

    Building building;
    Ghost ghost;

    building.ghost = &ghost;

    // load the building + hunters
    if (building_load(&building, config.building) != C_OK) {
        fprintf(stderr, "Failed to load building\n");
        return 1;
    }

    if (hunter_create(&building, config.crew) != C_OK) {
        fprintf(stderr, "Failed to load hunters\n");
        building_cleanup(&building);
        return 1;
    }
    HunterNode* current = building.hunter_list.head;
    while (current != NULL) {
        current->hunter->fear_limit = config.fear_max;
        current = current->next;
    }

    if (ghost_place(&building, &ghost) != C_OK) {
        fprintf(stderr, "Failed to place ghost\n");
        building_cleanup(&building);
        return 1;
    }

    building_print(&building);
    hunter_list_print(&building.hunter_list);

    if (!config.threaded) {
        while (!all_hunters_exited(&building) ||
               ghost.turns_remaining > 0) {

            // Ghost takes its turn first.
            if (ghost.turns_remaining > 0) {
                if (ghost_turn(&building, &ghost) != C_OK) {
                    fprintf(stderr, "Ghost turn failed\n");
                    break;
                }
            }

            // Each hunter takes a turn in crew order.
            current = building.hunter_list.head;

            while (current != NULL) {
                Hunter* hunter = current->hunter;

                if (!hunter->has_exited) {
                    if (hunter_turn(&building, hunter) != C_OK) {
                        fprintf(stderr, "Hunter turn failed\n");
                        break;
                    }
                }

                current = current->next;
            }
        }
    }
    else {
        printf("Threading not implemented\n");
    }

    printf("\nSimulation complete!\n");
    printf("Actual ghost: %s\n", ghost_to_string(ghost.type));

    HunterNode* cur_node = building.hunter_list.head;
    while (cur_node!=NULL) {
        printf("%s's exit reason: %s\n", cur_node->hunter->name, exit_reason_to_string(cur_node->hunter->exit_reason));
        cur_node = cur_node->next;
    }

    building_cleanup(&building);

    return 0;
}