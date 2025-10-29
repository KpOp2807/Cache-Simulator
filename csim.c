/********************************************
 * This code was written by Kaumil Patel - kap439     *
 * Group members:                                                       *
 *  Angelo Maniacci - amm928                                    *
 *  Kelvin Navarro - kn438                                           *
 *  Harshil Kamdar - hdk29                                          *
 *******************************************/
// include the libraries
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//define the strcut cache line 
// Define one line in a cache set
typedef struct {
    int valid;
    unsigned long long tag;
    int lru;
} CacheLine;

// Global counters for results, this will store the numbet of hits and misses and evictions that happen
int hit_count = 0;
int miss_count = 0;
int eviction_count = 0;
int global_time = 0;

// Function to create and initialize cache
CacheLine** init_cache(int S, int E) {
    
    // Allocate memory for S sets

    CacheLine** cache = malloc(S * sizeof(CacheLine*));
    
    for (int i = 0; i < S; i++) {
        // Each set has E lines
        cache[i] = malloc(E * sizeof(CacheLine));
        for (int j = 0; j < E; j++) {
            cache[i][j].valid = 0;
            cache[i][j].tag = 0;
        }
    }
    return cache;
}

// Function to free cache memory
 // Free each set and also free top-level pointer
void free_cache(CacheLine** cache, int S) {
    for (int i = 0; i < S; i++) {
        free(cache[i]);
    }
    free(cache);
}

// Simulate accessing a memory address in the cache
void access_cache(CacheLine** cache, int s, int E, int b, unsigned long long address) {
    unsigned long long set_index = (address >> b) & ((1 << s) - 1);
    unsigned long long tag = address >> (s + b);

    CacheLine* set = cache[set_index];
    global_time++;

    // First: Check for hit
    for (int i = 0; i < E; i++) {
        if (set[i].valid && set[i].tag == tag) {
            hit_count++;
            set[i].lru = global_time;  
            return;
        }
    }

    miss_count++;

    // Looking for empty line
    for (int i = 0; i < E; i++) {
        if (!set[i].valid) {
            set[i].valid = 1;
            set[i].tag = tag;
            set[i].lru = global_time;
            return;
        }
    }

    // If no empty line: do LRU eviction method like in the lecture
    eviction_count++;
    int lru_index = 0;
    int min_lru = set[0].lru;
    for (int i = 1; i < E; i++) {
        if (set[i].lru < min_lru) {
            min_lru = set[i].lru;
            lru_index = i;
        }
    }
    
    // Replace the least recently used line
    set[lru_index].tag = tag;
    set[lru_index].lru = global_time;
}

// MAIN FUNCTION
int main(int argc, char* argv[]) {
    int s = -1, E = -1, b = -1;       
    char* trace_file = NULL;         

    // Manually parse command-line arguments
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-s") == 0) s = atoi(argv[++i]);
        else if (strcmp(argv[i], "-E") == 0) E = atoi(argv[++i]);
        else if (strcmp(argv[i], "-b") == 0) b = atoi(argv[++i]);
        else if (strcmp(argv[i], "-t") == 0) trace_file = argv[++i];
    }

    if (s < 0 || E < 0 || b < 0 || trace_file == NULL) {
        printf("Usage: ./csim -s <s> -E <E> -b <b> -t <tracefile>\n");
        return 1;
    }

    // Total number of sets
    int S = 1 << s;  
     // Build cache
    CacheLine** cache = init_cache(S, E); 

    // Open the trace file for reading
    FILE* file = fopen(trace_file, "r");
    if (!file) {
        printf("Could not open trace file.\n");
        return 1;
    }

    // Variables to read each trace line
    char op;
    unsigned long long address;
    int size;

    // Loop through the trace file
    while (fscanf(file, " %c %llx,%d", &op, &address, &size) != EOF) {
        if (op == 'I') continue;  

        // Access cache once for L/S, twice for M
        access_cache(cache, s, E, b, address);
        if (op == 'M') {
            // Modify = load + store
            access_cache(cache, s, E, b, address);  
        }
    }

    // Cleaning 
    fclose(file);
    free_cache(cache, S);

    // Print result
    printf("hits:%d misses:%d evictions:%d\n", hit_count, miss_count, eviction_count);
    return 0;
}
