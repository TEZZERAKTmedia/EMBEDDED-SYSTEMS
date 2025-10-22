//================ Pointers and Arrays ==================

1.) Pointers and array are treated very similarly 

2.) Pointer are almost always pointing to the first element in an array.

3.) Each element (value) in an array has its own memory address


defining a pointer

    int x[] = {1, 2, 3};

// Make sure we define the type of pointer

    int *p = x; // also equal to  int *p = &x[0] 

4.) Pointers always store 1 address

5.) Dereferencing a pointer is essentially just calling upon that pointer 
to change/manipulate its value

    *p = 100
    
    /* This should change the array to {100, 2, 3}

6.) Pointers are essentially a c naming convention that allows us to easily,
utilize it's values without having to reference the full name or value
