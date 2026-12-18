#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/param.h"

#define BUFSIZE 8192

int run(char *argv[]){
  int pid;
  int status = 1;
  pid = fork();

  if(pid < 0){
    fprintf(2, "xargs: fork failed\n");
    return 1;
  }
  if(pid == 0){
    exec(argv[0], argv);
    fprintf(2, "xargs: exec %s failed\n", argv[0]);
    exit(1);
  }
  wait(&status);
  if(status != 0){
    return 1;
  }

  return status == 0 ? 0 : 1;
}

int wordsInCmd(char *cmd[], int cmdArgc, char *words[], int wordCounter){
  char *execArgv[MAXARG + 1];

  if(cmdArgc + wordCounter > MAXARG){
    fprintf(2, "xargs: too many arguments\n");
    return 1;
  }
  for(int i = 0; i < cmdArgc; i++){
    execArgv[i] = cmd[i];
  }
  for(int i = 0; i < wordCounter; i++){
    execArgv[cmdArgc + i] = words[i];
  }
  execArgv[cmdArgc + wordCounter] = 0;

  return run(execArgv);
}

int main(int argc, char *argv[]){
  int n = 0;
  int firstCmd = 1;
  int hasRead;
  int fail = 0;

  if(argc < 2){
    fprintf(2, "usage: xargs [-n N] cmd [args...]\n");
    exit(1);
  }
  if(strcmp(argv[1], "-n") == 0){
    if(argc < 4){
      fprintf(2, "usage: xargs [-n N] cmd [args...]\n");
      exit(1);
    }
    n = atoi(argv[2]);
    if(n < 1){
      fprintf(2, "usage: xargs [-n N] cmd [args...]\n");
      exit(1);
    }
    firstCmd = 3;
  }

  int cmdArgc = argc - firstCmd;

  if(cmdArgc >= MAXARG){
    fprintf(2, "usage: xargs [-n N] cmd [args...]\n");
    exit(1);
  }

  char *cmd[MAXARG];

  for(int i = 0; i < cmdArgc; i++){
    cmd[i] = argv[firstCmd + i];
  }

  int wordCounter = 0;
  static char storage[BUFSIZE];
  char *words[MAXARG];
  int pos = 0;
  int exists = 0;

  char c;

  while((hasRead = read(0, &c, 1)) == 1){
    if(c == ' ' || c == '\t' || c == '\n'){
      if(exists){
        storage[pos++] = '\0';
        exists = 0;
      }
      if(n == 0 && c == '\n' && wordCounter > 0){
        if(wordsInCmd(cmd, cmdArgc, words, wordCounter))
          fail = 1;

        wordCounter = 0;
        pos = 0;
      }
      if(n > 0 && wordCounter == n){
        if(wordsInCmd(cmd, cmdArgc, words, wordCounter))
          fail = 1;

        wordCounter = 0;
        pos = 0;
      }

    } 
    else {
      if(!exists){
        if(wordCounter >= MAXARG - cmdArgc){
          fprintf(2, "xargs: too many arguments\n");
          exit(1);
        }
        words[wordCounter++] = &storage[pos];
        exists = 1;
      }
      if(pos >= (BUFSIZE - 1)){
        fprintf(2, "xargs: input too long\n");
        exit(1);
      }

      storage[pos++] = c;
    }
  }

  if (hasRead < 0) {
    fprintf(2, "xargs: read failed\n");
    exit(1);
  }
  if(exists){
    storage[pos++] = '\0';
  }
  if(wordCounter > 0){
    if(wordsInCmd(cmd, cmdArgc, words, wordCounter))
      fail = 1;
  }

  exit(fail ? 1 : 0);
}
