typedef struct {
   int valid;
   uint16_t distances[8];
}  Snapshot;

Snapshot snapshot(void) {
     Snapshot s;
     s.valid;
     return s;
}

if (snapshot().valid > 0) {
   printf("Snapshot returned\n");
   return 0;
}
