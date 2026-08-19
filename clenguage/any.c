#include <stdio.h>

int any(char s1[], char s2[]);

int main(){
  char prueba[] = "toronto";
  char test[] = "ron";
  int result = any(prueba, test);
  printf("resultado: %d\n", result);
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

