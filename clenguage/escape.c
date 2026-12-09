/* Exercise 3-2: Write a function escape(s,t) that converts characters like
 * newline and tab into visible escape sequences like \n and \t as it 
 * copies the string t to s. Use a switch. Write a function for the other direction as well,
 * converting escape sequences into the real characters.*/

void escape(char s[], char t[]){
  int i, j;
  for(i = j = 0; t[i] != '\0'; i++){
    switch(t[i]){
      case '\n':
        s[j++] = '\\';
        s[j++] = 'n';
        break;
      case '\t':
        s[j++] = '\\';
        s[j++] = 't';
        break;
      default:
        s[j++] = t[i];
        break;
    }
  }
  s[j] = '\0';
}

/* Notice that i and j are not necessarily equal. Every newline or tab in the original
 * string occupies one character, bit its escaped representation occupies two.*/

void unescape(char s[], char t[]){
  int i, j;

  for(i = j = 0; t[i] != '\0'; i++){
    if(t[i] == '\\'){
      switch(t[++i]){
        case 'n':
          s[j++] = '\n';
          break;
        case 't':
          s[j++] = '\t';
          break;
        default:
          s[j++] = '\\';
          s[j++] = t[i];
          break;
      }
    }
    else {
      s[j++] = t[i];
    }
  }
  s[j] = '\0';
}

/* We increment i before evaluating the next character
 * because we already know that t[i] is a backslash */

//testing the functions
#include <stdio.h>

int main(void){
  char original[] = "Hello\nWorld\t!";
  char escaped[100];
  char unescaped[100];

  escape(escaped, original);
  printf("Escaped: %s\n", escaped);

  unescape(unescaped, escaped);
  printf("Unescaped: \n%s\n", unescaped);

  return 0;
}

