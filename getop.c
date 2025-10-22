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
       
*/
