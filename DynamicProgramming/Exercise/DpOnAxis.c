#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define HASH_SIZE 100003  // a prime number.

typedef struct {
    int N, K;
    int value;
} Status;

Status hashTable[HASH_SIZE];  // hashtable
bool used[HASH_SIZE];         // flag used position

// assistive funciion
inline int min(int a, int b) {
    return a < b ? a : b;
}

// first hash function
int hash1(Status s) {
    unsigned long long key = (unsigned long long)s.N * 1000007 + (unsigned long long)s.K;
    return (int)(key % HASH_SIZE);
}

// second hash function
int hash2(Status s) {
    unsigned long long key = (unsigned long long)s.N * 1000081 + (unsigned long long)s.K;
    return (int)(key % (HASH_SIZE - 1)) + 1;  // make sure not zero
}

// find s in hash table, if found return its value, otherwise return -1
int found(Status s) {
    int idx = hash1(s);
    int step = hash2(s);
    int start = idx;
    
    // linear search, until find empty or same places
    while (used[idx]) {
        if (hashTable[idx].N == s.N && hashTable[idx].K == s.K) {
            return hashTable[idx].value;
        }
        idx = (idx + step) % HASH_SIZE;
        if (idx == start) break;  // prevent endless loop
    }
    return -1;
}

// insert s into hashtable.
void append(Status s) {
    int idx = hash1(s);
    int step = hash2(s);
    
    // find empty places
    while (used[idx]) {
        // if already exist, then overwrite.
        if (hashTable[idx].N == s.N && hashTable[idx].K == s.K) {
            hashTable[idx].value = s.value;
            return;
        }
        idx = (idx + step) % HASH_SIZE;
    }
    
    // insert new status
    hashTable[idx] = s;
    used[idx] = true;
}

int min_steps(int N, int K) {
    if (N >= K) {
        return N - K;
    }
    
    Status tmp = {N, K, 0};
    int val = found(tmp);
    if (val != -1) {
        return val;
    }
    
    int res = K - N;  //the upper bound (step by step)
    
    if (K % 2 == 0) {
        res = min(res, min_steps(N, K / 2) + 1);
    } else {
        res = min(res, min_steps(N, (K - 1) / 2) + 2);
        res = min(res, min_steps(N, (K + 1) / 2) + 2);
    }
    
    tmp.value = res;
    append(tmp);
    
    return res;
}

int main() {
    int N, K;
    scanf("%d %d", &N, &K);
    
    //initialization
    memset(used, 0, sizeof(used));
    
    printf("%d\n", min_steps(N, K));
    
    return 0;
}