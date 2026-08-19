#include <stdio.h>

void squeeze(char s[], int c);
void squeezes(char s1[], char s2[]);
int main(){
  char prueba[] = "toronto";
  char elim[] = "or";
  squeezes(prueba, elim);
  printf("%s\n", prueba);
  return 0;
}

/* squeeze: delete all c from s */
void squeeze(char s[], int c){
  int i, j;
  for(i = j = 0; s[i] != '\0'; i++)
    if(s[i] != c)
      s[j++] = s[i];
  s[j] = '\0';
}

// deletes each character in s1 that appears in s2
void squeezes(char s1[], char s2[]){
  int i;
  for(i=0; s1[i] != '\0'; i++)
    squeeze(s1, s2[i]);
}
