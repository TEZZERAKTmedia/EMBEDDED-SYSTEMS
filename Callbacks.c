typedef struct {
    int id;
    char name[32];
} Device;

void setName(Device *d, const char *name) {
    snprintf(d->name, sizeof(d->name),"%s", name);
}

int main() {
   Device sawyer = { .id = 123 };
   setName(&sawyer, "SAWYER");
   printf("Device %d: %s\n", sawyer.id, sawyer.name);
}
