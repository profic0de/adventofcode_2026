#include <stdio.h>

typedef unsigned short uint16_t;

uint16_t elements[1<<(2*8-1)], *ptr = elements;

int main() {
    uint16_t item, max[3] = {0};
    FILE* file = fopen("input.txt", "r+");
    while (fscanf(file, "%hu\n", &item)>0)
        elements[item]++;

    while (ptr-elements<sizeof(elements)/2) {
        uint16_t val = ptr[0];
        if (val > elements[max[0]]) max[0] = ptr-elements;
        else if (val > elements[max[1]]) max[1] = ptr-elements;
        else if (val > elements[max[2]]) max[2] = ptr-elements;

        ptr++;
    }

    printf("%d\n", max[0]*max[1]*max[2]);

    return 0;
}