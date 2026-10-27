#include "kernel/types.h"

#include "user/user.h"



int

main(void)

{

  int i, j, pid, pr;

  volatile unsigned long acc;

  for(i = 0; i < 3; i++) {

    pid = fork();

    if(pid < 0) {

      printf("Error en fork\n");

      exit(1);

    }


    if(pid == 0) {

      pr = (i + 1) * 3;

      if(setpriority(getpid(), pr) < 0)

        printf("No se asigno prioridad\n");

      printf("Inicio PID=%d prioridad=%d\n", getpid(), pr);

      acc = 0;

      for(j = 0; j < 100000000; j++)

        acc += j % 7;

      printf("Fin PID=%d pr=%d resultado=%lu\n", getpid(), pr, acc);

      exit(0);

    }

  }

  for(i = 0; i < 3; i++)

    wait(0);

  exit(0);

}
