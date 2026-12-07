#include <stdio.h>
#include <stdlib.h>

int* twoSum(int* nums, int numsSize, int target, int* returnSize) {
    int* res = (int*)malloc(2 * sizeof(int));
    for (int i = 0; i < numsSize; i++) {
        for (int j = i + 1; j < numsSize; j++) {
            if (nums[i] + nums[j] == target) {
                res[0] = i;
                res[1] = j;
                *returnSize = 2;
                return res;
            }
        }
    }
    *returnSize = 0;
    free(res);
    return NULL;
}

int main(void) {
    int nums1[] = {2, 7, 11, 15};
    int size1 = 0;
    int* ans1 = twoSum(nums1, 4, 9, &size1);
    printf("Test 1: [%d, %d]\n", ans1[0], ans1[1]);
    free(ans1);

    int nums2[] = {3, 3};
    int size2 = 0;
    int* ans2 = twoSum(nums2, 2, 6, &size2);
    printf("Test 2: [%d, %d]\n", ans2[0], ans2[1]);
    free(ans2);

    return 0;
}
