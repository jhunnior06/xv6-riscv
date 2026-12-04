#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
  char *fin = sbrk(0);
  volatile char *invalida = fin + 4096;
  printf("Intentando acceso fuera del heap...\n");
  *invalida = 'X';
  printf("ERROR: acceso invalido aceptado\n");
  exit(0);
}
