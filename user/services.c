#include "kernel/types.h"

#include "user/user.h"



#define NSERV      5

#define TRABAJO    50000000



struct servicio {

  char *nombre;

  char *desc;

  int prioridad;

};



struct servicio serv[NSERV] = {

  {"backup",    "Copia de seguridad",    8},

  {"webserver", "Servidor web publico",  3},

  {"dbupdate",  "Actualizacion de BD",   5},

  {"analytics", "Analisis de registros", 7},

  {"monitor",   "Monitoreo de recursos", 2},

};


void

trabajar(void)

{

  volatile unsigned long acc = 0;

  int j;

  for(j = 0; j < TRABAJO; j++)

    acc += j % 7;

}



int

main(void)

{

  int i, pid, t0, t1, base;



  base = uptime();

  setpriority(getpid(), 1);

  printf("== Simulacion de servicios (inicio en tick %d) ==\n", base);

  for(i = 0; i < NSERV; i++){

    pid = fork();

    if(pid < 0){

      printf("Error en fork\n");

      exit(1);

    }

    if(pid == 0){

      if(setpriority(getpid(), serv[i].prioridad) < 0)

        printf("No se asigno prioridad a %s\n", serv[i].nombre);

      t0 = uptime() - base;

      printf("[INICIO] %s PID=%d prioridad=%d tick=%d\n",

             serv[i].nombre, getpid(), serv[i].prioridad, t0);

      trabajar();

      t1 = uptime() - base;

      printf("[FIN] %s PID=%d prioridad=%d tick=%d\n",

             serv[i].nombre, getpid(), serv[i].prioridad, t1);

      exit(0);

    }

  }

  for(i = 0; i < NSERV; i++)

    wait(0);

  printf("== Total: %d ticks ==\n", uptime() - base);

  exit(0);

}
