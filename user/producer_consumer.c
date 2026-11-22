// Lab 07 - Problema del productor-consumidor con semáforos en xv6-riscv.
// Uso:  producer_consumer [sync|nosync]      (sync es el modo por defecto)
//
// 2 productores generan 12 enteros únicos (0..11); 2 consumidores retiran 6
// cada uno del búfer circular del kernel (capacidad 4). Los consumidores envían
// lo retirado al padre por un pipe; el padre verifica pérdidas y duplicados.

#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

#define NPROD     2
#define NCONS     2
#define NITEMS    12
#define BUFSIZE   4
#define PER_PROD  (NITEMS / NPROD)   // 6
#define PER_CONS  (NITEMS / NCONS)   // 6

static void
productor(int id, int sync, int empty, int full, int mutex, int pfd[2])
{
  close(pfd[0]);
  close(pfd[1]);
  for(int k = 0; k < PER_PROD; k++){
    int item = id * PER_PROD + k;      // productor 0 -> 0..5, productor 1 -> 6..11
    if(sync){
      sem_wait(empty);                 // P(empty): espera un hueco libre
      sem_wait(mutex);                 // P(mutex): entra a la sección crítica
    }
    pc_put(item);
    if(sync){
      sem_signal(mutex);               // V(mutex)
      sem_signal(full);                // V(full): hay un elemento más
    }
  }
  exit(0);
}

static void
consumidor(int sync, int empty, int full, int mutex, int pfd[2])
{
  close(pfd[0]);                       // el consumidor solo escribe en el pipe
  for(int k = 0; k < PER_CONS; k++){
    if(sync){
      sem_wait(full);                  // P(full): espera un elemento
      sem_wait(mutex);                 // P(mutex)
    }
    int item = pc_get();
    if(sync){
      sem_signal(mutex);               // V(mutex)
      sem_signal(empty);               // V(empty): hay un hueco más
    }
    if(write(pfd[1], &item, sizeof(item)) != sizeof(item)){
      fprintf(2, "consumidor: error al escribir en el pipe\n");
      exit(1);
    }
  }
  close(pfd[1]);
  exit(0);
}

int
main(int argc, char *argv[])
{
  int sync = 1;
  if(argc > 1){
    if(strcmp(argv[1], "nosync") == 0)
      sync = 0;
    else if(strcmp(argv[1], "sync") != 0){
      fprintf(2, "uso: producer_consumer [sync|nosync]\n");
      exit(1);
    }
  }

  int empty = -1, full = -1, mutex = -1;
  if(sync){
    empty = sem_alloc("empty", BUFSIZE);   // espacios libres
    full  = sem_alloc("full", 0);          // elementos disponibles
    mutex = sem_alloc("mutex", 1);         // exclusión mutua
    if(empty < 0 || full < 0 || mutex < 0){
      fprintf(2, "no se pudieron crear los semaforos\n");
      exit(1);
    }
  }

  pc_reset();

  int pfd[2];
  if(pipe(pfd) < 0){
    fprintf(2, "pipe fallo\n");
    exit(1);
  }

  printf("Modo: %s\n", sync ? "sync" : "nosync");

  for(int i = 0; i < NPROD; i++){
    int pid = fork();
    if(pid < 0){ fprintf(2, "fork fallo\n"); exit(1); }
    if(pid == 0)
      productor(i, sync, empty, full, mutex, pfd);
  }
  for(int i = 0; i < NCONS; i++){
    int pid = fork();
    if(pid < 0){ fprintf(2, "fork fallo\n"); exit(1); }
    if(pid == 0)
      consumidor(sync, empty, full, mutex, pfd);
  }

  // El padre solo lee: cierra el extremo de escritura para ver EOF.
  close(pfd[1]);

  int visto[NITEMS];
  for(int i = 0; i < NITEMS; i++) visto[i] = 0;

  int recibidos = 0, errores = 0, faltantes = 0;
  int item;
  while(read(pfd[0], &item, sizeof(item)) == sizeof(item)){
    recibidos++;
    printf("Consumido: %d\n", item);
    if(item < 0 || item >= NITEMS)
      errores++;                       // -1 u otro valor inválido
    else if(visto[item])
      errores++;                       // duplicado
    else
      visto[item] = 1;
  }
  close(pfd[0]);

  for(int i = 0; i < NPROD + NCONS; i++)
    wait(0);

  for(int i = 0; i < NITEMS; i++)
    if(!visto[i]) faltantes++;

  if(sync){
    sem_free(empty);
    sem_free(full);
    sem_free(mutex);
  }

  printf("Recibidos=%d Errores=%d Faltantes=%d\n", recibidos, errores, faltantes);
  exit(0);
}
