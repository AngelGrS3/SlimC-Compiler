#include <stdio.h>
#include <stdlib.h>

#define MAX 10
#define PI 3.14

const int BASE = 5;
const double FACTOR = 2.0;

int calcular(int a, int b) {
  int suma = a + b;
  return suma;
}

double promedio(int a, int b) { return calcular(a, b) / 2.0; }

int main() {
  int int = 4;
  int total = calcular(x, BASE);
  double media = promedio(x, BASE);

  /* Sentencia if-else */
  if (x > 0) {
    total = calcular(x, BASE);
  } else {
    total = 0;
  }

  /* Sentencia while */
  while (x < BASE) {
    x = x + 1;
  }

  /* Sentencia for */
  int i = 0;
  for (i = 0; i < MAX; i = i + 1) {
    total = total + 1;
  }

  printf("total = %d, media = %.1f\n", total, media);

  /* --- Errores semanticos intencionales --- */

  /* Error: aridad incorrecta */
  int falta = calcular(x);

  /* Error: variable fuera de ambito */
  int invisible = a;

  /* Error: tipo incompatible en argumento */
  int incompatible = calcular(2.5, BASE);

  /* Error: reasignacion de constante */
  BASE = 10;

  return 0;
}
