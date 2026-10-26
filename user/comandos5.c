#include "kernel/types.h"

#include "kernel/fcntl.h"

#include "user/user.h"



#define NUM 5



int main(void) {

  int fd = open("datos.txt", O_CREATE | O_WRONLY | O_TRUNC);

  if (fd < 0) {

    printf("Error al crear datos.txt\n");

    exit(1);

  }

  char *texto = "hola xv6\nsistemas operativos\nprocesos y exec\nfork wait exit\n";

  write(fd, texto, strlen(texto));

  close(fd);



  char *cmd_ls[]   = {"ls", 0};

  char *cmd_echo[] = {"echo", "Hola", "desde", "exec", 0};

  char *cmd_cat[]  = {"cat", "datos.txt", 0};

  char *cmd_wc[]   = {"wc", "datos.txt", 0};

  char *cmd_grep[] = {"grep", "proc", "datos.txt", 0};

  char **cmds[NUM] = {cmd_ls, cmd_echo, cmd_cat, cmd_wc, cmd_grep};



  printf("Padre PID=%d\n", getpid());



  for (int i = 0; i < NUM; i++) {

    int pid = fork();

    if (pid < 0) {

      printf("Error en fork\n");

      break;

    }

    if (pid == 0) {

      printf("Hijo %d PID=%d ejecuta %s\n", i + 1, getpid(), cmds[i][0]);

      exec(cmds[i][0], cmds[i]);

      printf("Error: exec %s fallo\n", cmds[i][0]);
      exit(1);
    }

    }

    int pid, estado;
    while ((pid = wait(&estado)) >= 0)
    printf("Padre: hijo PID=%d termino con estado %d\n", pid, estado);
    printf("Padre: todos los hijos terminaron\n");
    exit(0);
}
          
