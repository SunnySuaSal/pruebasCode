#include <stdio.h>
#define MAXLENGTH 1000

int getLine(char line[], int maxLine);
void reverse(char line[], int len);

int main(){
  int len;
  char line[MAXLENGTH];
  while((len = getLine(line, MAXLENGTH)) > 0){
    reverse(line, len);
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

void reverse(char line[], int len){
  for(int i=len - 2; i >= 0; --i){
    putchar(line[i]);
  }
  putchar('\n');
}
