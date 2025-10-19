include

int escape(s1, s2) {
    for (int i = 0; s1[i] != '\0'; i++) {
       if( s1[i] == '-' && i > 0;  s1[i+1] != '\0') {
            char start = s1[i - 1];
            char start = s1[i + 1];

            if ((isalpha(start) && isalpha(end) && start < end) ||
                 (isdigit(start) && isdigit(end) && start < end) {
                for (int c = start + 1; c < end; c++) 
                   s2[out++] = (char)c;
            } else {
                s2[out++] = s1[i];
            }
       } else {
           s2[out++] = s1[i];
       }
    }
    s2[out] = '\0'
}
