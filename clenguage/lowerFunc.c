/* lower: convert c to lowercase; ASCII only */
int lower(int c){
  if(c > = 'A' && c <= 'Z')
    return c + 'a' - 'A';
  else
    return c;
}
