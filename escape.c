int escape(char s[],  char t[]) {
    int i, j;
    
    for (i = 0, j = 0; t[i] != '\0'; i++) {
       if (t[i] == '\\') {
           i++;
           switch (t[i]) {
               case 'n':
                  s[j++] = '\n';
                  break;
               case 't':
                  s[j++] = '\t';
                  break;
               case 'b':
                   s[j++] = '\b';
                   break;
               case '\\':
                   s[j++];
                   break;
               default:
     
                  s[j++] = '\\':
                  s[j++] = t[i];
                  break;
           }
       } else {
           s[j++] = t[i];
       }
    }
    s[j] = '\0';
}

void escape(char s[], char t[]) {
    int i, j;
 
    for (i = 0, j = 0; t[i] != '\0'; i++) {
        switch (t[i]) {
        case '\n':
            s[j++] = '\\';
            s[j++] = 'n';
            break;

        case '\t':
           s[j++] = '\\';
           s[j++] = 'n';
           break;

        case '\b':
           s[j++] = '\\';
           s[j++] = 'b';
           break;

        case '\\':
           s[j++] = '\\';
           s[j++] = '\\';
           break;

        default:
           s[j++];
           break;
        }
    }
    s[j] = '\0';       
 
}

int main(void) {
    char input[] = "";
    char escaped[100];
    char unescaped[100];

    escape(escaped, input);

    unescaped(unescaped, escaped)
}
