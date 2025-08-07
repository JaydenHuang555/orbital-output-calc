#include "stdio.h"
#include "bitdefs.h"
#include "JsonRead.h"
#include "stdlib.h"
#include "Getter.h"
#include "Data.h"
#include "Engine.h"

#define DEFAULT "team.jsonc"

int HandleFile(const char *fname) {
    FILE *stream = fopen(fname, "r");
    if(!stream) {
        fprintf(stderr, "unable to open stream to %s\n", fname);
        return 1;
    }

    s8 *buff = JsonRead(stream);
    volatile struct OrbitalReactData_t info = ParseOrbitalJson(buff);
    printf("total for team %s is: %lu\n", info.team, Engine_Calculate(info));
    printf("%s\n", buff);
    free(buff);
    return 0;
}

s32 main(s32 argc, s8 **argv) {
    if(argc < 2) {
        printf("no args found, defaulting to %s\n", DEFAULT);
        HandleFile(DEFAULT);
    }
    for(s32 i = 1; i < argc; i++) 
        HandleFile(argv[i]);
    return 0;
}
