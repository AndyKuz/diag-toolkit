# include <stdio.h>

void swap(int *a, int *b) {
	// int *a -> an integer address to a[0], and same with b
	// what if someone passed in swap(1,2)?
	// 	so since int *a that is telling the compiler that a is holding an address, maybe compiler catches it?
	
	int tmp = *a; 	// int var tmp is holding value at address a
	*a = *b; 		// value at address = value at address b
	*b = tmp; 		// value at address b = tmp (which was original value at address a)	
} // swap(int *a, int *b)

int main(void) {
	int x = 5;
	int y = 10;

	printf("original values are x = %d; y = %d\n", x, y);
	swap(&x, &y);
	printf("original values are x = %d; y = %d\n", x, y);

	// swap(0x000000,0x00000); // haha guess that counts as an address!
}
