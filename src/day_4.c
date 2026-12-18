#include <stdio.h>
#include <malloc.h>

typedef unsigned long uint64_t;
typedef unsigned char uint8_t;
uint64_t total_instructions;

size_t min(size_t a, size_t b) {
	return a<b?a:b;
}

void* memcpy(void* dest, const void* src, size_t n) {
	uint8_t* d = (uint8_t*)dest;
	uint8_t* s = (uint8_t*)src;
	while (n--)
		d++[0] = s++[0];
	return dest;
}

size_t strlen(char* str) {
	char* p=str;
	while (*p) p++;
	return p-str;
}

int strncmp(char* s1, char* s2, size_t n) {
	while (n--)
		if (*s1++!=*s2++&&s2[-1]!='?')
			return s1[-1]-s2[-1];
	return 0;
}

int printer(char goal[32], char* sequence) {
	char printed[64]={0}, *p=printed;
	size_t c = strlen(sequence);
	// printf("%s %s\n", goal, sequence);
	while (strncmp(printed, goal, strlen(goal))) {
		if (strlen(printed)>strlen(goal))
			return (free(sequence), 1);
		size_t n = 0;
		n = 0;
		while (n<c) *p++ = sequence[n++];
	}
	return (free(sequence), 0);
}

char* unique(char* str) {
	char* r = malloc(8), *ptr = str, *ret = r, arr[256]={0};
	uint8_t i = 0;
	while (*ptr) arr[(uint8_t)*ptr++] = 1;
	while (++i) if (arr[i]&&i!='?') *ret++=i;
	if (ret-r==0) *ret++ = 'r';
	*ret = 0;
	r[7] = ret-r;
	return r;
}

char* sequence(char goal[32], size_t i) {
	char* instrs = unique(goal), *ret=calloc(1, 32), *base=ret;
	// while (*p&&*p!='?') p++;
	// memcpy(base, goal, p-goal);
	// ret += p-goal;

	uint8_t n = instrs[7];
	while (i--) {
		*ret++ = instrs[i%n];
		i /= n;
	}
	
	free(instrs);
	// printf("%s - %s\n", base, goal);
	return base;
}

int main() {
	FILE* file = fopen("input.txt", "r");
	char str[32];
	while (fscanf(file, "%s\n", str)>0) {
		size_t i = 0;

		while (++i) {
			int r = printer(str, sequence(str, i));
			if (!r) break;
		}
		
		// while ((r=printer(str, instr, i++))>0)
		// 	smallest = smallest>r?r:smallest;
		char* s = sequence(str,i);
		total_instructions += strlen(s);
		// printf("%s - %s (%d)\n", str, s);
		free(s);
	}
	printf("%zu\n", total_instructions);

	return 0;
}