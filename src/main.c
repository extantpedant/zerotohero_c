#include <stdio.h>
#include <assert.h>
#include "kv.h"
#include <strings.h>

int main(int argc, char *argv[]) {
    int db_size;
    if (argc < 2) {
        db_size = 256;
    } else {
        db_size = atoi(argv[1]);
    }
    
    kv_t *db = kv_init(db_size);
    assert(db != nullptr);
    assert(db->capacity == db_size);
    assert(db->count == 0);


    printf("%p\n", db);
    printf("%ld\n", db->capacity);

    kv_put(db, "hee", "haw");
    kv_put(db, "foo", "bar");
    kv_put(db, "arg", "baz");


    //printf("%s: %s", db->entries[idx].key, db->entries[idx].value);

    int allocation_errors = 0;
    int db_full_errors = 0;

    for (char i = 0x41; i < 0x5b; i++) {
        for (char j = 0x41; j < 0x5b; j++) {
            char key[] = {i, j, 0};
            char value[] = {j, i, 'v', 'a', 'l', 'u', 'e', 0};
            int result = kv_put(db, (char*)key, (char*)value);
            if (-2 == result) {
                db_full_errors++;
            }
            if (-1 == result) {
                allocation_errors++;
            }

        }
    }
    


    for (int i=0; i < db->capacity; i++) {
        if (nullptr != db->entries[i].key) {
            printf("[%d] %s:\t %s\n", i, db->entries[i].key, db->entries[i].value);
        }
    }

    printf("DB full %d times\n", db_full_errors);
    printf("Allocation errors %d\n", allocation_errors);
    printf("DB size %zu\n", db->count);

    kv_free(db);
}
