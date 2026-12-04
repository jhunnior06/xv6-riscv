#include "kernel/types.h"
#include "user/user.h"

#define PAGES 4
#define PAGE_SIZE 4096

int
main(int argc, char *argv[])
{
  int lazy = (argc > 1 && strcmp(argv[1], "lazy") == 0);
  int bytes = PAGES * PAGE_SIZE;
  char *p = lazy ? sbrklazy(bytes) : sbrk(bytes);

  if (p == SBRK_ERROR) {
    printf("Error al reservar memoria\n");
    exit(1);
  }

  printf("Modo: %s; reservado: %d bytes\n",
         lazy ? "LAZY" : "EAGER", bytes);
  printf("Reserva realizada; todavia no escribimos.\n");
  for (int i = 0; i < PAGES; i++) {
    p[i * PAGE_SIZE] = 'A' + i;
    printf("Escritura realizada en posicion %d\n", i);
  }
  if (sbrk(-bytes) == SBRK_ERROR) {
    printf("Advertencia: no se pudo reducir heap\n");
  }
  exit(0);
}
