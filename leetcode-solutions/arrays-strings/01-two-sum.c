#include <stdio.h>
#include <stdlib.h>

int* twoSum(int* nums, int numsSize, int target, int* returnSize) {
    int cap = numsSize * 2 + 1;
    int* keys = (int*)malloc((size_t)cap * sizeof(int));
    int* vals = (int*)malloc((size_t)cap * sizeof(int));
    unsigned char* used = (unsigned char*)calloc((size_t)cap, sizeof(unsigned char));
    int* res = (int*)malloc(2 * sizeof(int));
    *returnSize = 0;

    if (!keys || !vals || !used || !res) {
        free(keys);
        free(vals);
        free(used);
        free(res);
        return NULL;
    }

    for (int i = 0; i < numsSize; i++) {
        int need = target - nums[i];
        int slot = (int)((unsigned int)need % (unsigned int)cap);
        while (used[slot]) {
            if (keys[slot] == need) {
                res[0] = vals[slot];
                res[1] = i;
                *returnSize = 2;
                free(keys);
                free(vals);
                free(used);
                return res;
            }
            slot = (slot + 1) % cap;
        }

        int insSlot = (int)((unsigned int)nums[i] % (unsigned int)cap);
        while (used[insSlot] && keys[insSlot] != nums[i]) {
            insSlot = (insSlot + 1) % cap;
        }
        used[insSlot] = 1;
        keys[insSlot] = nums[i];
        vals[insSlot] = i;
    }

    free(keys);
    free(vals);
    free(used);
    free(res);
    return NULL;
}

int main(void) {
    int nums1[] = {2, 7, 11, 15};
    int size1 = 0;
    int* ans1 = twoSum(nums1, 4, 9, &size1);
    printf("Test 1 (Typical): [%d, %d] (expected [0, 1])\n", ans1[0], ans1[1]);
    free(ans1);

    int nums2[] = {3, 3};
    int size2 = 0;
    int* ans2 = twoSum(nums2, 2, 6, &size2);
    printf("Test 2 (Duplicates): [%d, %d] (expected [0, 1])\n", ans2[0], ans2[1]);
    free(ans2);

    int nums3[] = {-3, 4, 3, 90};
    int size3 = 0;
    int* ans3 = twoSum(nums3, 4, 0, &size3);
    printf("Test 3 (Negatives): [%d, %d] (expected [0, 2])\n", ans3[0], ans3[1]);
    free(ans3);

    return 0;
}
