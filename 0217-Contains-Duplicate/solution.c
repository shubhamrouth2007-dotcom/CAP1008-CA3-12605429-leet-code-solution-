bool containsDuplicate(int* nums, int numsSize) {int capacity = 1 << 18;

int* table = (int*)malloc(capacity * sizeof(int));
char* used = (char*)calloc(capacity, sizeof(char));

for (int i = 0; i < numsSize; i++) {
    unsigned int hash = (unsigned int)nums[i];

    hash ^= hash >> 16;
    hash *= 0x7feb352dU;
    hash ^= hash >> 15;
    hash *= 0x846ca68bU;
    hash ^= hash >> 16;

    int index = hash & (capacity - 1);

    while (used[index]) {
        if (table[index] == nums[i]) {
            free(table);
            free(used);
            return true;
        }

        index = (index + 1) & (capacity - 1);
    }

    used[index] = 1;
    table[index] = nums[i];
}

free(table);
free(used);

return false;
    
}