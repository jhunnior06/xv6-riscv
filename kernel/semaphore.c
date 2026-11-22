#include "types.h"
#include "param.h"
#include "memlayout.h"
#include "riscv.h"
#include "spinlock.h"   // spinlock.h debe ir antes de semaphore.h
#include "proc.h"       // myproc()
#include "defs.h"
#include "semaphore.h"

static struct semaphore sems[MAX_SEMAPHORES];

void
sem_init_all(void)
{
  for(int i = 0; i < MAX_SEMAPHORES; i++){
    sems[i].used = 0;
    sems[i].value = 0;
    sems[i].waiters = 0;
    sems[i].name[0] = 0;
    initlock(&sems[i].lock, "sem");
  }
}

int
sem_alloc(const char *name, int initial)
{
  if(initial < 0) return -1;
  for(int i = 0; i < MAX_SEMAPHORES; i++){
    struct semaphore *s = &sems[i];
    acquire(&s->lock);
    if(!s->used){
      s->used = 1;
      s->value = initial;
      s->waiters = 0;
      safestrcpy(s->name, name, sizeof(s->name));
      release(&s->lock);
      return i;
    }
    release(&s->lock);
  }
  return -1;
}
