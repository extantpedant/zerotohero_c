#include <kv.h>
#include <stdio.h>
#include <string.h>

kv_t *kv_init(size_t capacity) {
    if (capacity == 0) return nullptr;

    kv_t *table = malloc(sizeof(kv_t));
    if (table == nullptr) return nullptr;

    table->capacity = capacity;
    table->count = 0;

    table->entries = calloc(sizeof(kv_entry_t), capacity);
    if (table->entries == nullptr) {
        free(table); // avoid leaking table if entries malloc fails
        return nullptr;
    }

    return table;
}

void kv_free(kv_t *db) {
    free(db->entries);
    free(db);
    return;
}

size_t hash(char *val, size_t capacity) {
    //val better be a null terminated string
    // capacity > 0;
    size_t hash = 0x13371337deadbeef;

    while(*val) {
        hash ^= *val;
        hash = hash << 8;
        hash += *val;
        val++;
    }

    return hash % capacity;

}

// errors -1 if allocation error, -2 if full
int kv_put(kv_t *db, char *key, char *value){
    if ( db == nullptr || key == nullptr || value == nullptr ) return -1;
    size_t idx = hash(key, db->capacity);

    size_t tombstone_idx = -1;

    // collisions handled by bumping down array
    // deletions handled by tombstoning
    for (int i = 0; i < db->capacity - 1; i++) {
        size_t real_idx = (idx + i)%db->capacity;
        kv_entry_t *entry = &db->entries[real_idx];

        //if key is already set, update it
        if (nullptr != entry->key && (void*)TOMBSTONE != entry->key && !strcmp(entry->key, key))  {
            char *newval = strdup(value);
            if (nullptr == newval) return -1;
            entry->value = newval;

            return real_idx;
        }

        //slot is empty
        if (nullptr == entry->key ) {
            char *newval = strdup(value);
            if (nullptr == newval ) return -1;
            char *newkey = strdup(key);
            if (nullptr == newkey) return -1;

            entry->key = newkey;
            entry->value = newval;
            db->count++;
            
            return real_idx;
        }
        //slot is tombstoned. note the index and continue looking for matches
        if ((void*)TOMBSTONE == entry->key) {
            tombstone_idx = real_idx;
            continue;
        }
    }
    // found tombstoned entry and no other matching entries
    if (-1 != tombstone_idx) {
        kv_entry_t *entry = &db->entries[tombstone_idx];
        char *newval = strdup(value);
        if (nullptr == newval ) return -1;
        char *newkey = strdup(key);
        if (nullptr == newkey) return -1;

        entry->key = newkey;
        entry->value = newval;
        db->count++;
            
        return tombstone_idx;
    }

    // db is full
    return -2;

}
