#include "types.h"
#include "stat.h"
#include "user.h"

#define MAX_LINES 512
#define MAX_LEN 128

int rev=0, num=0, uniq=0;

int cmp_lex(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int cmp_num(const void *a, const void *b) {
    int va = atoi(*(char **)a);
    int vb = atoi(*(char **)b);
    return va - vb;
}

int main(int argc, char *argv[]) {
    char *lines[MAX_LINES];
    int nlines = 0;

    // parse flags
    int argi = 1;
    for(; argi < argc && argv[argi][0]=='-'; argi++){
        char *f = argv[argi]+1;
        while(*f){
            if(*f=='r') rev=1;
            else if(*f=='n') num=1;
            else if(*f=='u') uniq=1;
            f++;
        }
    }

    // open file or stdin
    int fd;
    if(argi < argc){
        fd = open(argv[argi], 0);
        if(fd < 0){
            printf(2, "sort: cannot open %s\n", argv[argi]);
            exit();
        }
    } else fd = 0;

    // read lines
    char buf[MAX_LEN];
    int i = 0, n;
    char line[MAX_LEN];
    int pos = 0;
    while((n = read(fd, buf, sizeof(buf))) > 0){
        for(i = 0; i < n; i++){
            if(buf[i]=='\n' || pos >= MAX_LEN-1){
                line[pos] = 0;
                lines[nlines] = malloc(pos+1);
                strcpy(lines[nlines++], line);
                pos = 0;
            } else line[pos++] = buf[i];
        }
    }
    if(pos > 0){
        line[pos] = 0;
        lines[nlines] = malloc(pos+1);
        strcpy(lines[nlines++], line);
    }
    if(fd != 0) close(fd);

    // sort lines
    for(int i = 0; i < nlines - 1; i++) {
        for(int j = 0; j < nlines - i - 1; j++) {
            int cmp_result;
            if(num) {
                cmp_result = cmp_num(&lines[j], &lines[j+1]);
            } else {
                cmp_result = cmp_lex(&lines[j], &lines[j+1]);
            }
            if(cmp_result > 0) {
                char *temp = lines[j];
                lines[j] = lines[j+1];
                lines[j+1] = temp;
            }
        }
    }

    // print lines
    for(i = 0; i < nlines; i++){
        int idx = rev ? nlines-1-i : i;
        if(uniq && idx>0 && strcmp(lines[idx], lines[idx-1])==0) continue;
        printf(1, "%s\n", lines[idx]);
    }

    // free memory
    for(i=0;i<nlines;i++) free(lines[i]);
    exit();
}
