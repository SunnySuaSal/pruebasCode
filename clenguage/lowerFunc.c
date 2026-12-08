/* lower: convert c to lowercase; ASCII only */
int lower(int c){
  if(c > = 'A' && c <= 'Z')
    return c + 'a' - 'A';
  else
    return c;
}

/* Exercise 2-10: Rewrite te function lower 
 * with a conditional expression instead of if-else*/

int lower2(int c){
  (c > = 'A' && c <= 'Z')? c += 'a' - 'A': c;
  return c;

}
