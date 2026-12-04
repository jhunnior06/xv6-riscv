// Lab 09 - Trabajo de aplicacion: menu de control del heap.
// Usa la syscall getmem() y sbrk() para aumentar, reducir y consultar
// el tamano virtual del proceso.
//  - Solo acepta cantidades entre 1 y MAXREQ bytes por solicitud.
//  - Solo reduce memoria que el propio programa agrego antes, para no
//    invadir la zona inicial del proceso (codigo, datos y pila).
#include "kernel/types.h"
#include "user/user.h"

#define MAXREQ (1024 * 1024)   // limite por solicitud: 1 MiB

// Lee una linea y la convierte en entero positivo.
// Devuelve -1 si la entrada esta vacia o tiene caracteres no numericos,
// y -2 si se llego al fin de la entrada (EOF).
static int
leer_entero(void)
{
  char buf[32];

  gets(buf, sizeof(buf));
  if(buf[0] == 0)
    return -2;                       // EOF: no hay mas entrada

  int i = 0, digitos = 0;
  while(buf[i] == ' ') i++;
  int inicio = i;
  while(buf[i] >= '0' && buf[i] <= '9'){ i++; digitos++; }
  while(buf[i] == ' ' || buf[i] == '\r' || buf[i] == '\n') i++;
  if(digitos == 0 || digitos > 9 || buf[i] != 0)
    return -1;                       // vacio, letras o numero demasiado grande
  return atoi(buf + inicio);
}

int
main(void)
{
  uint64 inicial = getmem();         // tamano al iniciar: no se puede reducir por debajo
  uint64 agregado = 0;               // bytes agregados por este programa

  printf("Tamanio virtual inicial: %lu bytes\n", inicial);

  for(;;){
    printf("\n=== MENU DE MEMORIA ===\n");
    printf("1. Aumentar heap\n");
    printf("2. Reducir heap\n");
    printf("3. Consultar memoria\n");
    printf("4. Salir\n");
    printf("Opcion: ");

    int op = leer_entero();
    if(op == -2){
      printf("\nFin de la entrada.\n");
      break;
    }

    if(op == 1){
      printf("Bytes a solicitar (1-%d): ", MAXREQ);
      int n = leer_entero();
      if(n < 1 || n > MAXREQ){
        printf("Cantidad no valida.\n");
        continue;
      }
      if(sbrk(n) == (char *)-1){
        printf("Error: sbrk no pudo asignar %d bytes.\n", n);
        continue;
      }
      agregado += n;
      printf("Operacion realizada. Tamanio actual: %lu bytes\n", getmem());

    } else if(op == 2){
      if(agregado == 0){
        printf("No hay memoria agregada por el programa para reducir.\n");
        continue;
      }
      printf("Bytes a liberar (1-%lu): ", agregado);
      int n = leer_entero();
      if(n < 1 || (uint64)n > agregado){
        printf("Cantidad no valida: solo se puede liberar lo agregado (%lu bytes).\n", agregado);
        continue;
      }
      if(sbrk(-n) == (char *)-1){
        printf("Error: sbrk no pudo liberar %d bytes.\n", n);
        continue;
      }
      agregado -= n;
      printf("Operacion realizada. Tamanio actual: %lu bytes\n", getmem());

    } else if(op == 3){
      uint64 actual = getmem();
      printf("Tamanio virtual actual: %lu bytes\n", actual);
      printf("  inicial: %lu bytes | agregado por el programa: %lu bytes\n",
             inicial, agregado);

    } else if(op == 4){
      printf("Saliendo. Tamanio final: %lu bytes\n", getmem());
      break;

    } else {
      printf("Opcion no valida.\n");
    }
  }
  exit(0);
}
