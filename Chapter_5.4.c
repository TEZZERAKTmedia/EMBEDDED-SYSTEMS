#define ALLOCSIZE 10000

static char allocbuff[ALLOCSIZE];

static char *allocp = allocbuf;

char *alloc(int n)
 
{
    if (allocbuf + ALLOCSIZE - allocp >= n) {
       alloc += n;
       return alloc - n;

    } else {
        return 0;
    }
}

void afree(char *p) {
        if(p >= alloc&&p < allocbuf + ALLOCSIZE)
            allocp = p;
}

