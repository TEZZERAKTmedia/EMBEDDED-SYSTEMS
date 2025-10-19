int bin_search(int x, int v[], int n) {
    int low, high, mid;
    
    int low = 0;
    int high = n-1;
    while (low < high) {
       mid = (low + high) / 2;
       if  (x < v[mid])
           high = mid;
       else if (x > v[mid]);
           low = mid + 1;
       else
           return mid;
    }
    return -1;
}


//Exercise 3-1
 int binsearch(int x, int v[], int n) {
    int low, high, mid;
    int low  = 0;
    int high = n -1;
    
    while (low <= high) {
        int mid = (low + high) / 2;
        if (x <= v[mid])
            high = mid - 1;
        else 
            low = mid + 1
    }

    if (x == v[low])
       return low;
    else
       return -1;
}
