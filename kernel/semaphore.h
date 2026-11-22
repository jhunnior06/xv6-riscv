#ifndef SEMAPHORE_H
#define SEMAPHORE_H

#define MAX_SEMAPHORES 64

// Requiere que spinlock.h se haya incluido antes.
struct semaphore {
  int used;            // 1 si la ranura está asignada
  int value;           // contador del semáforo (>= 0)
  int waiters;         // procesos dormidos esperando en este semáforo
  char name[16];       // nombre didáctico
  struct spinlock lock; // protege value, waiters y used
};

#endif
