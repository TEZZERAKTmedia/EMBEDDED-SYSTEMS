1.) What is the size of a integer, charater, double, and float

    int age = 27;
    int temp = -10;
    int count = 100;

    Each integer uses a fixed number of bytes and the range depends on those bytes

        1 byte (8 bits): -128 to 127

        2 bytes (16 bits): -32,768 to 32,767

        4 bytes (32 bits): about -2 billion to 2 billion



2.) Character (char)

    Stores a single character like 'A', '7'

    Always stores one byte (8 bits).


        char l = 'A';

    A char actually stores the ASCII example 'A' is 65 in ASCII


3.) Float and Double 

    Used for decimal (real) numbers.

        float price = 3.14f;        // 6-7 digits [4 bytes]

        double distance = 9.65324; // 15-16 digits precision 8 bytes

4.) Bytes and Value Size 

    Bytes are fixer per data type not based on the numbers value


5.) Pointers

    Pointers are a fixed type because they only store the address but that size can vary based off of the architecture

    4 bytes -  32 bit architecture 

    8 bytes - 65 bit architecture

    just like any other variable 

    it has t hole the address of some variable type (any)

What is a NULL Pointer

   Special pointer that has no address

         {
           int *p;
           p = NULL;
           printf("The value of p is %u", p;
           return 0;
         }
         output: The value of P is 0

         We can assign these ways as well

             int *ip = NULL;
 
             int *ip = 0;

         No dereferencing

         

What is a void pointer?

    void *ptr = &x;

    can point to any type 
    
    


What is ISR (Interrupt Service Routine)

    It is an interrupt handler - means, shall be called the momoent an interrupt is encountered

    Immediate Reaction is - Call the Subroutine correspoding to the interrupt

    That subroutine is called ISR

    What is a return type? ISR does not return anything


    What is Interrupt latency? 
     
        for example the time it take to interupt a youtube video when receiving a call


