#include "types.h"
#include "stat.h"
#include "user.h"

#define MAX_LINE 128

int ignore=0, linenum_flag=0, invert=0;

// simple lowercase conversion for -i
void strlower(char *s){
    for(;*s;s++){
        if(*s>='A' && *s<='Z') *s = *s - 'A' + 'a';
    }
}

// simple string search function (replacement for strstr)
char* mystrstr(char *haystack, char *needle) {
    int hlen = strlen(haystack);
    int nlen = strlen(needle);
    if (nlen == 0) return haystack;
    
    for (int i = 0; i <= hlen - nlen; i++) {
        int j;
        for (j = 0; j < nlen; j++) {
            if (haystack[i + j] != needle[j]) break;
        }
        if (j == nlen) return &haystack[i];
    }
    return 0;
}

int match_line(char *line, char *pattern){
    char lbuf[MAX_LINE], pbuf[MAX_LINE];
    strcpy(lbuf, line);
    strcpy(pbuf, pattern);
    if(ignore){
        strlower(lbuf);
        strlower(pbuf);
    }
    return mystrstr(lbuf, pbuf) != 0;
}

int main(int argc, char *argv[]){
    int argi = 1;
    for(; argi < argc && argv[argi][0]=='-'; argi++){
        char *f = argv[argi]+1;
        while(*f){
            if(*f=='i') ignore=1;
            else if(*f=='n') linenum_flag=1;
            else if(*f=='v') invert=1;
            f++;
        }
    }

    if(argi >= argc){
        printf(2, "Usage: grep [-i] [-n] [-v] pattern [file]\n");
        exit();
    }

    char *pattern = argv[argi++];
    int fd;
    if(argi < argc){
        fd = open(argv[argi], 0);
        if(fd < 0){
            printf(2, "grep: cannot open %s\n", argv[argi]);
            exit();
        }
    } else fd = 0;

    char buf[MAX_LINE], line[MAX_LINE];
    int n, pos=0, lineno=1;
    while((n = read(fd, buf, sizeof(buf))) > 0){
        for(int i=0;i<n;i++){
            if(buf[i]=='\n' || pos>=MAX_LINE-1){
                line[pos]=0;
                int matched = match_line(line, pattern);
                if((matched && !invert) || (!matched && invert)){
                    if(linenum_flag) printf(1, "%d:", lineno);
                    printf(1, "%s\n", line);
                }
                pos=0;
                lineno++;
            } else line[pos++] = buf[i];
        }
    }
    if(pos>0){
        line[pos]=0;
        int matched = match_line(line, pattern);
        if((matched && !invert) || (!matched && invert)){
            if(linenum_flag) printf(1, "%d:", lineno);
            printf(1, "%s\n", line);
        }
    }
    if(fd!=0) close(fd);
    exit();
}
