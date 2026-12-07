/* bitcount: count 1 bits in x */
int bitcount(unsigned x){
  int b;
  for(b=0; x != 0; x >>= 1)
    if(x &= 01)
      b++;
  return b;
}

/* Exercise 2-9: In a two's complement number system, x &= (x-1) deletes the
 * rightmost 1-bit in x. Explain why. Use this observation to write 
 * a faster version of bitcount*/

/* Is because of the overflow of the carry 1, in a two's complement number system,
 * x-1 = x + (-1) and -1 is represented by an all 1-bit secuence*/

int bitcount(unsigned x){
  int b = 0;
  while (x != 0) {
    x &= (x-1);
    b++
  }
  return b;
}

//Obtained elegantly from the original, one and only StackOverflow website.
