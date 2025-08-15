#include <stdio.h>
#include <stdlib.h>

// 比较函数（升序）
int compareFloats(const void* a, const void* b) {
    float fa = *(const float*)a;
    float fb = *(const float*)b;
    if (fa > fb) return 1;
    else if (fa < fb) return -1;
    else return 0;
}

int main() {
    int n;
    printf("请输入要输入的浮点数个数: ");
    scanf_s("%d", &n);

    float* arr = (float*)malloc(n * sizeof(float));
    if (arr == NULL) {
        printf("内存分配失败！\n");
        return 1;
    }

    printf("请输入 %d 个浮点数:\n", n);
    for (int i = 0; i < n; i++) {
        scanf_s("%f", &arr[i]);
    }

    // 使用 qsort 排序
    qsort(arr, n, sizeof(float), compareFloats);

    printf("从小到大排序结果为:\n");
    for (int i = 0; i < n; i++) {
        printf("%.2f ", arr[i]);
    }
    printf("\n");

    free(arr);
    return 0;
}
