//objective: write the following for loop
//wothout using && or ||

for (i = 0; i < lim-1 && (c=getchar()) != '\n' && c != EOF; ++i)
  s[i] = c;

//First valid option: using ifs
i = 0;
while(i < lim-1){
  c = getchar();

  if(c == EOF)
    break;

  if(c == '\n')
    break;

  s[i] = c;
  ++i;
}
s[i] = '\0';

//Second option: using a flag
i = 0;
int done = 0;

while(!done){
  if(i >= lim-1)
    done = 1;
  else{
    c = getchar();
    if(c == EOF)
      done = 1;
    else if(c == '\n')
      done = 1;
    else{
      s[i] = c;
      ++i;
    }
  }
}
s[i] = '\0';
