#include <stdio.h>
void escaped(void) {
    printf("line\n", "text");
    printf("line\\n", "text");
    printf("\t\"%s\"\r\n", "text");
    printf("\n\n", "text");
    printf("a\0b", "text");
}
