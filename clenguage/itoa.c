/* itoa: convert n to characters in s */
void itoa(int n, char s[]){
  int i, sign;

  if((sign = n) < 0) //record sign
    n = -n; //make positive for the operations
  i = 0;
  do { //generate digits in reverse order
    s[i++] = n % 10 + '0'; //get next digit
  } while((n /= 10) > 0); //delete it
  if(sign < 0)
    s[i++] = '-';
  s[i] = '\0';
  reverse(s);
}

/* Exercise 3-4: In a two's complement number representation, our version of 
 * itoa does not handle the largest negative number, that is, the value of 
 * n equal to -(2^{wordsize})-1. Explain why not. Modify it to print that value 
 * correctly, regardless of the machine on which it runs.*/

/* En sistema de complemento a 2, un numero de 8bits puede almacenar el rango de valores
 * -128 <= n <= 127 por el bit que se usa para el signo.
 *  El problema esta en la instruccion 
 *  n = -n;
 *  Cuando n tiene el valor mas negativo posible, intentar cambiarle el signo
 *  produce un desbordamiento (overflow), porque el resultado no cabe en el tipo int.*/

/* Una forma de solucionar este problema, es simplemente evitar convertir el numero completo
 * de negativo a positivo y hacerlo digito por digito.
 * Recordemos que en C, la division entera trunca hacia 0 y el operador modulo conserva el 
 * signo del dividendo.
 * -123 % 10 = -3
 * -123 / 10 = -12
 *  tenemos entonces: */

void itoa2(int n, char s[]){
  int i, sign;

  sign = n;
  i = 0;

  do {
    s[i++] = (n < 0 ? -(n % 10) : n % 10) + '0';
  } while((n /= 10) != 0);

  if(sign < 0)
    s[i++] = '-';

  s[i] = '\0';
  reverse(s);
}

