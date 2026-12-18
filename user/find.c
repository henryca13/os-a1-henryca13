#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"
#include "kernel/param.h"

int match(char *pattern, char *name){
    if(*pattern == '\0'){
      return *name == '\0';
    }
    if (*pattern == '*'){
      return (match((pattern + 1), name) || (*name != '\0' && match(pattern, (name + 1))));
    }
    return (*name != '\0' && *pattern == *name && match(pattern + 1, (name + 1)));
}

void find(char *path, char *pattern, char *type){
  char buf[512], *p;
  int toFind;
  struct dirent de;
  struct stat st;

  if ((toFind = open(path, O_RDONLY)) < 0){
    fprintf(2, "find: cannot open %s\n", path);
    exit(1);
  }
  if (fstat(toFind, &st) < 0){
    fprintf(2, "find: cannot stat %s\n", path);
    close(toFind);
    exit(1);
  }
  if (st.type != T_DIR){
    close(toFind);
    return;
  }
  if (strlen(path) + 1 + DIRSIZ + 1 > sizeof buf){
    fprintf(2, "find: path too long\n");
    close(toFind);
    exit(1);
  }
  strcpy(buf, path);
  p = buf + strlen(buf);
  if (p == buf || p[-1] != '/'){
    *p++ = '/';
  }

  while (read(toFind, &de, sizeof(de)) == sizeof(de)){
    if (de.inum == 0){
      continue;
    }
    memmove(p, de.name, DIRSIZ);
    p[DIRSIZ] = '\0';
    if (strcmp(p, ".") == 0 || strcmp(p, "..") == 0){
      continue;
    }
    if (stat(buf, &st) < 0){
      fprintf(2, "find: cannot stat %s\n", buf);
      close(toFind);
      exit(1);
    }
    if (match(pattern, p) && (*type == 'x' || (*type == 'd' && st.type == T_DIR) || (*type == 'f' && (st.type == T_FILE || st.type == T_DEVICE)))){
      printf("%s\n", buf);
    }
    if (st.type == T_DIR)
      find(buf, pattern, type);
  }
  close(toFind);
}

int main(int argc, char *argv[])
{
  if(argc < 2){
    fprintf(2, "find: requires a name to search for\n");
    exit(1);
  } 
  else if (argc == 2){
    find(".", argv[1], "x");
  } 

  else if (argc == 3){
    find(argv[1], argv[2], "x");
  } 

  else if (argc == 4){
    fprintf(2, "find: '-type' used, but type not specified\n");
    exit(1);
  }

  else if(*argv[4] != 'f' && *argv[4] != 'd'){
    fprintf(2, "find: type can only be 'f' (files only) or 'd' (dirs only)\n");
    exit(1);
  }
  else {
    find(argv[1], argv[2], argv[4]);
  }
  exit(0);
}