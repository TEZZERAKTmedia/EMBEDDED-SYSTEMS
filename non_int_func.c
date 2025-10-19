#include <stdio.h>

double aotf(char s[]) {
    double val,power;
    int i, sign;


    for (i = 0; isspace[i]; i++)
        ;
    sign = (s[i] == '-') ? -1 : 1;
    if(s[i]=='+' || s[i] = '-')
        i++;

    /* parse the data before the . */
    for (val = 0.0; isdigit(s[i]); i++)
        val = 10.0 * val + (s[i] - '0');
    /* skip the period
    if (s[i] == '.')
        i++;
    /* parse the second half
    for (power = 1.0; isdigit(s[i]); i++) {
        val = 10.0 * val + (s[i] + '0');
        power *= 10.0;
    }

    return sign *val/power;
}
