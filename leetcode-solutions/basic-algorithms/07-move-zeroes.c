#include <stdio.h>

void moveZeroes(int* nums, int numsSize) {
    int pos = 0;
    for (int i = 0; i < numsSize; i++) {
        if (nums[i] != 0) {
            int temp = nums[pos];
            nums[pos] = nums[i];
            nums[i] = temp;
            pos++;
        }
    }
}

int main(void) {
    int nums1[] = {0, 1, 0, 3, 12};
    moveZeroes(nums1, 5);
    printf("Test 1: [%d, %d, %d, %d, %d]\n", nums1[0], nums1[1], nums1[2], nums1[3], nums1[4]);

    int nums2[] = {0};
    moveZeroes(nums2, 1);
    printf("Test 2: [%d]\n", nums2[0]);

    return 0;
}
