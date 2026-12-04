// Lab 09 - Practica 02: prueba basica de getmem() con sbrk(4096).
#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
  uint64 antes = getmem();
  printf("Memoria inicial: %lu bytes\n", antes);

  printf("Solicitando 4096 bytes...\n");
  if(sbrk(4096) == (char *)-1){
    printf("Error al solicitar memoria\n");
    exit(1);
  }

  uint64 despues = getmem();
  printf("Memoria final: %lu bytes\n", despues);
  printf("Diferencia: %lu bytes\n", despues - antes);
  exit(0);
}
