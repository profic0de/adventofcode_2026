#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <malloc.h>

#define map(x, y) ((x)+(y)*size>=size*size?0:map[(x)+(y)*size])
typedef unsigned char uint8_t;
uint8_t* buf, *map;
size_t size, squares;

void find_square(size_t x, size_t y, size_t skip) {
	if (!map(x, y)) return;
	size_t dx=x, t=0, square_size=0;
	while (++dx < size) {
		if (map(dx, y)) {
			if (++t<=skip) continue;
			square_size = dx-x;
			break;
		}
	} if (square_size) {
		uint8_t check = 1;
		check *= map(x+square_size, y);
		check *= map(x+square_size, y+square_size);
		check *= map(x,      y+square_size);
		squares += check;
		find_square(x, y, t);
	}
}

int main() {
	int fd = open("input.txt", O_RDONLY);
	size_t len = lseek(fd, 0, SEEK_END);
	lseek(fd, 0, SEEK_SET);
	buf = malloc(len+1);
	read(fd, buf, len);
	buf[len] = 0;

	uint8_t* ptr = buf;
	while (*++ptr!='\n');
	size = ptr-buf;

	map = malloc(size*size), ptr = buf;
	size_t i = 0;
	while (ptr[0]) {
		char ch = *ptr++;
		if (ch=='\n') continue;
		map[i++] = ch=='#';
	}

	size_t x, y=0;
	while (y++<size) {
		x = 0;
		while (x++<size)
			find_square(x-1, y-1, 0);
	}

	printf("%zu\n", squares);

	return 0;
}

