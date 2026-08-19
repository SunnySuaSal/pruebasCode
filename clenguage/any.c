#include <stdio.h>

int any(char s1[], char s2[]);

int main(){
  char prueba[] = "toronto";
  char test[] = "ron";
  char test2[] = "abc";
  char prueba2[] = "canada";
  int result = any(prueba, test);
  int result2 = any(prueba2, test);
  printf("resultado: %d\n", result);
  printf("resultado 2: %d\n", result2);
  printf("resultado 3: %d\n", any(prueba, test2));
  printf("resultado 4; %d\n", any(prueba2, test2));
  return 0;
}

// return the first location in s1 where any character from s2 occurs
// returns -1 if s1 contains no characters from s2
int any(char s1[], char s2[]){
  //check every s1[] for every s2
  int i, j;
  for(i=0; s1[i] != '\0'; i++)
    for(j=0; s2[j] != '\0'; j++)
      if(s1[i] == s2[j])
        return i;
  return -1;
}

