#include <stdio.h>
#include "stack.h"

int main() {
    printf("Graphing Calculator Starting...\n");
    Stack* myStack = initStack(10);
    if (myStack != NULL) {
        printf("Stack initialized successfully.\n");
    }
    return 0;
}
