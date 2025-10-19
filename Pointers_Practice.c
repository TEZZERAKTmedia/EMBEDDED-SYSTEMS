#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void generateMessage(char **outStr, const char *name) {
    if (outStr == NULL || name == NULL) return -1;

    const char *prefix = "Hello, ";
    const char *suffix = "!";
    size_t totalLen = strlen(prefix) + strlen(suffix) + strlen(name) + 1;

    *outStr = malloc(totalLen); 
    if (*outStr == NULL) return -2;

    snprintf(*outStr, totalLen, "%s%s%s", prefix, suffix, name);
    return 0;
}

void destroyMessage(char **outStr) {
    if (outStr && *outStr) {
        free(*outStr);
        *outStr = NULL; //prevent dangling
    }
}

int main(void) {
    char *msg = NULL;
    
    if (createMessage(&msg, "Trentyn") == 0) {

    } else {

    return 1;
    }
}


