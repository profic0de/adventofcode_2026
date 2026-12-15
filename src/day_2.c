#include <stdio.h>

typedef unsigned char uint8_t;
typedef unsigned long uint64_t;

int main() {
	FILE* file = fopen("input.txt", "r");
	uint8_t map[6] = "roygbv", instr;
	uint64_t i = 0;
	while (fscanf(file, "%c", &instr)>0) {
		while (map[++i%sizeof(map)]!=instr);
		
	}

	printf("%zu\n", i);

	return 0;
}