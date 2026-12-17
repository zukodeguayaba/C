
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
/*
 * Este programa lo que hace es encontrar y aproximar el valor de pi mediante el
 * metodo de montecarlo se calcula tomando puntos dentro de un cuadrado que a su
 * vez tiene un circulo dentro
 * los puntos se generan de manera aleatoria dentro del cuadrado, si cae dentro
 * del circulo se suma 1 a inside\ al momento de calcular tenemos que
 * multiplicar x4 la cantidad de puntos dentro del ciruclo y dividirlo entre la
 * cantidad de puntos generados esa division nos dara como resultado una
 * aproximacion muy burda de pi.
 */

float randome() {
  return (rand() % 2 - 1 + (1.0 * rand() / RAND_MAX));
} // genera un numero en el intervalo [-1,1] con decimales

int main() {
  float x, y;
  int inside = 0;
  int iterate = 1000000;

  srand(time(NULL));

  for (int i = 0; i < iterate; i++) {
    x = randome();
    y = randome();

    if (x * x + y * y <= 1)
      inside += 1;
  }
  printf("La cantidad de puntos dentro del circulo son: %d\n", inside);
  printf("La aproximacion de pi es: %f\n", 4.0 * inside / iterate);
  printf("Cantidad de iteraciones: %d\n", iterate);

  return 0;
}
