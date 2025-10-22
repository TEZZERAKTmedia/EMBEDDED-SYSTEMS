#include <stdio.h>

#define MAXVAL 100 /*maximum depth of value stack*/

int sp = 0; // next free stack position

double_val[MAXVAL];

/* push: push onto stack */

void push(double f){
    if(sp < MAXVAL)
        val[sp++]=f;
    else 
       printf("Stack full cant push %g\n", f);
} 

/*POP: pop and return value from the top*/

double pop(void) {
    if (sp > 0)
        return val[--sp];
    else
        printf("There is nothing in the stack");
    return 0.0;
} 




