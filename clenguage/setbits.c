#include <stdio.h>
#include <limits.h>

void printBinary(unsigned int n){
  //Calculate total bits in an unsigned int (tipically 32)
  int numBits = sizeof(n) * CHAR_BIT;

  for(int i = numBits - 1; i >= 0; i--){
    //Shift the target bit to the rightmost position and isolate it
    printf("%u",(n >> i) & 1);

    //Optional: add a space every 4 bits for readability
    if(i % 4 == 0 && i != 0)
      printf(" ");
  }
  printf("\n");
}

unsigned setbits(unsigned x, int p, int n, unsigned y){
  unsigned mask = ~(~0 << n);
  int shift = p+1-n;

  unsigned clear = ~(mask << shift);
  unsigned bits = (y & mask) << shift;

  return (x & clear) | bits;
}

int main(){
  unsigned int x = 182;
  unsigned int y = 144;
  x = setbits(x,4,3,y);
  printBinary(x);

  return 0;
}
