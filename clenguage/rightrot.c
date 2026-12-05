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

/* Exercise 2-8: Write a function rightrot(x,n) that
 * returns the value of the integer x rotated to 
 * the right by n bit positions */

unsigned rightrot(unsigned int x, int n){
  int shifts = (sizeof(x) * CHAR_BIT) - n;
  unsigned bits = (x & ((~0U) >> shifts)) << shifts;

  x = x >> n;

  return x | bits;
}

//If you ask ChatGPT, it proposes the following function,
//which I demonstrated produces equivalent results to mine
unsigned rightrot2(unsigned int x, int n){
  int shifts = sizeof(x) * CHAR_BIT;
  unsigned mask = ~(~0U << n);
  unsigned bits = (x & mask) << shifts;

  x = x >> n;

  return x | bits;
}

int main(){
  unsigned int x = 182;
  printBinary(x);
  x = rightrot(x,3);
  printBinary(x);

  return 0;
}
