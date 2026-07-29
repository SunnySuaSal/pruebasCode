/* Exercise 2-3: Write the function htoi(s), which converts a string of
 * hexadecimal digits (including an optional 0x or 0X) into its equivalent
 * integer value. The allowable digits are 0 through 9, a through f, and A through F */

int htoi(char s[]){
  int i, num, digit;
  num = 0;
  if(s[0] == '0' && (s[1] == 'x' || s[1] == 'X'))
    i = 2;
//solution: you already had the version for base10, 
// just adapt it for base 16
  while (s[i] != '\0') {
    if(s[i] >= '0' && s[i] <= '9')
      digit = s[i] - '0';
    else if(s[i] >= 'a' && s[i] <= 'f')
      digit = s[i] - 'a' + 10; //distance from a and that +10
    else if(s[i] >= 'A' && s[i] <= 'F')
      digit = s[i] - 'A' + 10;
    else
      break;

    num = 16 * num + digit;
    ++i;
  }
  retutn num;
}
