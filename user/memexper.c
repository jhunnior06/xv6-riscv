// Lab 09 - Practica 03: crecimiento y reduccion del heap con sbrk().
#include "kernel/types.h"
#include "user/user.h"

void
mostrar(char *etapa)
{
  printf("%s: %lu bytes\n", etapa, getmem());
}

int
main(void)
{
  mostrar("Inicio");

  if(sbrk(1024) == (char *)-1) exit(1);
  mostrar("Tras +1024");

  if(sbrk(4096) == (char *)-1) exit(1);
  mostrar("Tras +4096");

  if(sbrk(8192) == (char *)-1) exit(1);
  mostrar("Tras +8192");

  if(sbrk(-4096) == (char *)-1) exit(1);
  mostrar("Tras -4096");

  exit(0);
}
