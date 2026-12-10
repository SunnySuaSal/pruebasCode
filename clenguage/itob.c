/* Exercise 3-5: Write the function itob(n,s,b) that converts the integer n
 * into a base b character representation in the string s. 
 * In particular, itob(n,s,16) formats n as a hexadecimal integer in s*/

/* The idea is the same as in itoa, using the modulo and division
 * just add a digits array for when the base uses letters. 
 * In general:
 * digit = n mod b
 * n /= b*/

//works with 2 <= b <= 16
void itob(int n, char s[], int b){
  int i, sign;

  sign = n;
  i = 0;

  char digits[] = "0123456789ABCDEF";

  do {
    s[i++] = digits[(n < 0 ? -(n % b) : n % b)];
  } while((n /= b) != 0);

  if(sign < 0)
    s[i++] = '-';

  s[i] = '\0';
  reverse(s);
}
