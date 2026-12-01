/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
int** threeSum(int* nums, int numsSize, int* returnSize, int** returnColumnSizes) {// Sort the array using insertion sort
for (int i = 1; i < numsSize; i++) {
    int key = nums[i];
    int j = i - 1;

    while (j >= 0 && nums[j] > key) {
        nums[j + 1] = nums[j];
        j--;
    }

    nums[j + 1] = key;
}

int capacity = 16;

int** result = (int**)malloc(capacity * sizeof(int*));
*returnColumnSizes = (int*)malloc(capacity * sizeof(int));

*returnSize = 0;

for (int i = 0; i < numsSize - 2; i++) {

    if (nums[i] > 0) {
        break;
    }

    if (i > 0 && nums[i] == nums[i - 1]) {
        continue;
    }

    int left = i + 1;
    int right = numsSize - 1;

    while (left < right) {

        int sum = nums[i] + nums[left] + nums[right];

        if (sum < 0) {
            left++;
        }
        else if (sum > 0) {
            right--;
        }
        else {
            if (*returnSize == capacity) {
                capacity *= 2;

                result = (int**)realloc(
                    result, capacity * sizeof(int*)
                );

                *returnColumnSizes = (int*)realloc(
                    *returnColumnSizes, capacity * sizeof(int)
                );
            }

            result[*returnSize] = (int*)malloc(3 * sizeof(int));

            result[*returnSize][0] = nums[i];
            result[*returnSize][1] = nums[left];
            result[*returnSize][2] = nums[right];

            (*returnColumnSizes)[*returnSize] = 3;
            (*returnSize)++;

            int leftValue = nums[left];
            int rightValue = nums[right];

            while (left < right && nums[left] == leftValue) {
                left++;
            }

            while (left < right && nums[right] == rightValue) {
                right--;
            }
        }
    }
}

return result;
    
}