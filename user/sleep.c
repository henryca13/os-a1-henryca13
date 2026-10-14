#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
  
  
int main(int argc, char *argv[])
{
  int x  = atoi(argv[1]);
  int err = 0;

  if (argc == 1 || argc > 2){
    err = 1;
  }
  
  int i = 0;
  while (argv[1][i] != '\0'){
    switch (argv[1][i]){
      case '0':
        break;
      case '1':
        break;
      case '2':
        break;
      case '3':
        break;
      case '4':
        break;
      case '5':
        break;
      case '6':
        break;
      case '7':
        break;
      case '8':
        break;
      case '9':
        break;
      default:
        err = 1;
    }
    if (err == 1){
      break;
    }
    i++;
  }
  
  // fprintf(1, "TESTING IF SLEEP PROGRAM RUNS\n");
  if (err == 1){
    fprintf(2, "usage: sleep <ticks>\n");
    exit(1);
  }
  else {
    pause(x);
    // fprintf(1, "SUCCESSFULLY SLEPT \n");
    exit(0);
  }
}