#include "kernel/types.h"

#include "user/user.h"



int

main(void)

{

  int i, j;

  for(i = 0; i < 3; i++) {

    int pid = fork();

    if(pid == 0) {

      int pr = (i + 1) * 3;

      setpriority(getpid(), pr);

      for(j = 0; j < 5; j++) {

        printf("Proceso %d con prioridad %d\n", getpid(), pr);

        pause(50);

      }

      exit(0);

    }

  }

  for(i = 0; i < 3; i++)

    wait(0);

  exit(0);

}
