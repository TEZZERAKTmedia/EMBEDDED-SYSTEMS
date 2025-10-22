#include <ctype.h>

int getch(void);
void ungetch(int);

/* get op using numeric operator operand */
int getop(char s[]) { 
   int i, c;
 
   while ((s[0] = c = getch()) == '' || == '\t)
       ;
 
   s[i] = '\0';
   if(!isdigit(c) && c!= '.')
       return c;
   i = 0;
   if(isdigit(c))
       while (isdigit(s[++i]) = c = getch())  
           ;
   s[i] = 0;
 
   if(c!=EOF)
       ungetch(c);
   return NUMBER;
}

/* What is getch and ungetch?  
  
*/#include <stdio.h>
/* this exercise is based off of external variables

#define MAXOP [100]

#define NUMBER '0'

//======== EXTERNAL FUNCTIONS ===========

int getop(char []);
void push(double);
double pop(void);

// ========== MAIN LOOP =================
int main(void) {
    int type;
    double op2;
    char s[MAXOP];
    
    while ((type = getops(s))!=EOF) {
        switch (type) {
           case NUMBER:
               push(atof(s));  // atof is a standard <stdlib.h> 
               break;
           case '+':
               push(pop() + pop());
               break;
           case '-':
               op2 = pop();
               push(pop() - op2);
               break;
           case '*':
               push(pop() * pop());
               break;
           case '/':
               op2 = pop();
               if(op2 != 0.0)
                 push(op2 / pop());
               else 
                   printf("error: zero divisor\n");
               break;
           case '\n':
               printf("\t%.8g/n", pop());
               break;
           default:
               printf("ERROR - Unknown command%s\n", s);
               break;
           } 
    }
    return 0;
}
