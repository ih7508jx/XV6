#include "types.h"
#include "stat.h"
#include "user.h"
#include "fs.h"
#include "fcntl.h"
// #include "string.c"

#define MAXFILES 40 // maximum files to list

char*
safestrcpy(char *s, const char *t, int n)
{
  char *os;

  os = s;
  if(n <= 0)
    return os;
  while(--n > 0 && (*s++ = *t++) != 0)
    ;
  *s = 0;
  return os;
}

struct fileinfo {
  char name[DIRSIZ+2];
  int type;
  int ino;
  int size;
};

void binarysort(void *base, int n, int size, int (*cmp)(const void *, const void *))
{
  char *b = (char*)base;
  char tmp[size];
  for(int i=1; i<n; i++){
    int j = i;
    memmove(tmp, b + i*size, size);
    while(j > 0 && cmp(b + (j-1)*size, tmp) > 0){
      memmove(b + j*size, b + (j-1)*size, size);
      j--;
    }
    memmove(b + j*size, tmp, size);
  }
}

char*
fmtname(char *path,int dir)
{
  static char buf[DIRSIZ+2];
  char *p,*q;

  // Find first character after last slash. 
  for(p=path+strlen(path); p >= path && *p != '/'; p--);
  p++;

  q=p+strlen(p);
  if (dir){
    *q='/';
    *(q+1)='\0';
  }

  if(strlen(p) >= DIRSIZ)
    return p;
  memmove(buf, p, strlen(p));
  buf[strlen(p)] = '\0';
  return buf;
}

// Descending size order
int cmp_size(const void *a, const void *b) {
  struct fileinfo *fa = (struct fileinfo*)a;
  struct fileinfo *fb = (struct fileinfo*)b;
  return fb->size - fa->size; // largest first first
}

void
ls(char *path, int sortFlag)
{
  char buf[512], *p;
  int fd;
  struct dirent de;
  struct stat st;

  struct fileinfo files[MAXFILES];
  int nfiles = 0;

  if((fd = open(path, O_RDONLY)) < 0){
    printf(2, "ls: cannot open %s\n", path);
    return;
  }

  if(fstat(fd, &st) < 0){
    printf(2, "ls: cannot stat %s\n", path);
    close(fd);
    return;
  }

  switch(st.type){
  case T_DEV:
  case T_FILE:
    printf(1,"%s %d %d %d\n", fmtname(path,0), st.type, st.ino, st.size);
    break;

  case T_DIR:
    if(strlen(path) + 1 + DIRSIZ + 1 > sizeof buf){
      printf(2,"ls: path too long\n");
      break;
    }
    strcpy(buf, path);
    p = buf+strlen(buf);
    *p++ = '/';
    while(read(fd, &de, sizeof(de)) == sizeof(de)){
      if(de.inum == 0)
        continue;
      memmove(p, de.name, DIRSIZ);
      p[DIRSIZ] = 0;
      if(stat(buf, &st) < 0){
        printf(2,"ls: cannot stat %s\n", buf);
        continue;
      }
      if(nfiles < MAXFILES){
        struct fileinfo *f = &files[nfiles++];
        safestrcpy(f->name, fmtname(buf, st.type == T_DIR ? 1:0), sizeof(f->name));
        f->type = st.type;
        f->ino = st.ino;
        f->size = st.size;
      }
    }

    // -s flag: sort by size
    if(sortFlag)
      binarysort(files, nfiles, sizeof(files[0]), cmp_size);

    // print all files
    for(int i=0; i<nfiles; i++){
      printf(1, "%s %d %d %d\n", files[i].name, files[i].type, files[i].ino, files[i].size);
    }
    break;
  }
  close(fd);
}

int
main(int argc, char *argv[])
{
  int i;
  int sortFlag = 0;
  int argstart = 1;

  if(argc > 1 && strcmp(argv[1], "-s") == 0){
    sortFlag = 1;
    argstart = 2;
  }

  if(argc < argstart+1){
    ls(".", sortFlag);
    exit();
  }
  for(i=argstart; i<argc; i++)
    ls(argv[i], sortFlag);

  exit();
}
