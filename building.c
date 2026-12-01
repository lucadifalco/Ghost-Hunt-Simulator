#include "defs.h"
#include "building.h"
#include <string.h>

int  building_load(struct Building* building, const char* path) {
    FILE* fd;
    // open file in read binary mode ("rb")
    fd = fopen(path, "rb");
    if (!fd) {
        printf("ERROR: Could not open file\n");
        return C_ERR_IO;
    }

    /* --- HEADER READING --- */

    // check if the file is valid (i.e. starts with BLDG)
    char header[16];

    fread(header, sizeof(header), 1, fd);
    if (strncmp(header, "BLDG", 4) != 0) {
        printf("Yikes... first four characters don't match 'BLDG'\n");
        fclose(fd);
        return C_ERR_BAD_INPUT;
    }

    for (int i = 0; i < 16; i++) {
        printf("%02X\n", (unsigned char)header[i]);
    }

    // extract necessary info
    building->entry_room = header[5];
    printf("Entry room: %d\n", building->entry_room); //should be 0
    building->room_count = (header[6] | (header[7] << 8));
    printf("%d, %d\n", header[6], header[7]);
    printf("Room count: %d\n", building->room_count); //should be 4
    // close the file
    fclose(fd);

    return C_OK; //will change later to C_OK
}


void building_print(const struct Building* building) {

}


void building_cleanup(struct Building* building) {

}