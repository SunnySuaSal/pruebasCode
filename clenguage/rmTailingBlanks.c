#include <stdio.h>

#define MAXLENGTH 1000

int getLine(char line[], int maxLine);
int countTailingBlanks(char line[], int len);

int main(){
  int c, len, new;
  char line[MAXLENGTH];

  while((len = getLine(line, MAXLENGTH)) > 0){
    new = (len - countTailingBlanks(line, len)) - 1;
    //print new first characters
    for(int i=0; i<new; i++){
      putchar(line[i]);
    }
    //put the newline symbol at the end
    putchar('\n');
  }

  return 0;
}

/* getline: read a line into s, return length */
int getLine(char s[], int lim){
  int c, i, len;
  i = len = 0;
  //for(i=0; i < lim-1 && (c = getchar()) != EOF && c != '\n'; ++i)
  while((c = getchar()) != EOF && c != '\n'){
    if(i < lim-1){ //if there is space
      s[i++] = c;
    }
    ++len;
  }
  //store the newline if there is room
  if(c == '\n'){
    if(i < lim-1)
      s[i++] = c;
    ++len;
  }

  //remember always the sring terminator at the end
  s[i] = '\0';
  return len;
}

int countTailingBlanks(char line[], int len){
  int i, cont;
  i = len - 1;
  cont = 0;
  while(line[--i] == ' '){ //as long as you keep finding tailing blanks
    //remove them from the array
    cont++;
  }
  return cont;
}

