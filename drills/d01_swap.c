# include <assert.h>
# include <stdio.h>

void swap(int *a, int *b) {
	// int *a -> an integer address to a[0], and same with b
	// what if someone passed in swap(1,2)?
	// 	so since int *a that is telling the compiler that a is holding an address, maybe compiler catches it?
	int tmp;
	
	tmp = *a; 	// int var tmp is holding value at address a
	*a = *b; 		// value at address = value at address b
	*b = tmp; 		// value at address b = tmp (which was original value at address a)	
} // swap(int *a, int *b)

int main(void) {
	int x;
	int y;
	int original_x;
	int original_y;

	x = 5;
	y = 10;
	original_x = x;
	original_y = y;
	
	printf("original values are x = %d; y = %d\n", x, y);
	swap(&x, &y);
	assert(((original_x) == y) & ((original_y) == x));
	printf("swapped values are  x = %d; y = %d\n", x, y);

	// swap(0x000000,0x00000); // haha guess that counts as an address! (NULL pointer...)
}
