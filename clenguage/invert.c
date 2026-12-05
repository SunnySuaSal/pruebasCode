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

unsigned invert(unsigned x, int p, int n){
  unsigned mask = ~(~0<<n);
  unsigned shift = p+1-n;
  return x ^ (mask << shift);
}

int main(){
  unsigned int x = 182;
  printBinary(x);
  x = invert(x,4,3);
  printBinary(x);
  return 0;
}
