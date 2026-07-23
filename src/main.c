#include <stdio.h>
#include <assert.h>
#include "kv.h"

int main(int argc, char *argv[]) {
    kv_t *db = kv_init(256);
    assert(db != nullptr);
    assert(db->capacity == 256);
    assert(db->count == 0);


    printf("%p\n", db);
    printf("%ld\n", db->capacity);

    kv_put(db, "hee", "haw");
    kv_put(db, "foo", "bar");
    kv_put(db, "arg", "baz");


    //printf("%s: %s", db->entries[idx].key, db->entries[idx].value);

    


    for (int i=0; i < db->capacity; i++) {
        if (nullptr != db->entries[i].key) {
            printf("[%d] %s:\t %s\n", i, db->entries[i].key, db->entries[i].value);
        }
    }

    kv_free(db);
}
