#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef struct MParam
{
    uint8_t row;
    uint8_t column;
    float** data;
} *Matrix;

// 创建矩阵并分配内存
Matrix createMatrix(uint8_t row, uint8_t col)
{
    struct MParam* m = (struct MParam*)malloc(sizeof * m);
    if (!m) return NULL;

    m->row = row;
    m->column = col;

    m->data = (float**)malloc(row * sizeof * m->data);
    if (!m->data) { free(m); return NULL; }

    /* VS(C89) 需要提前声明循环变量 */
    uint8_t i;
    for (i = 0; i < row; ++i) {
        m->data[i] = (float*)malloc(col * sizeof * m->data[i]);
        if (!m->data[i]) {
            /* 失败时把前面分配的释放掉 */
            uint8_t k;
            for (k = 0; k < i; ++k) free(m->data[k]);
            free(m->data);
            free(m);
            return NULL;
        }
    }

    return (Matrix)m;
}

// 从键盘输入矩阵
void inputMatrix(Matrix m)
{
    for (uint8_t i = 0; i < m->row; i++)
    {
        for (uint8_t j = 0; j < m->column; j++)
        {
            printf("请输入第 %d 行第 %d 列的元素: ", i + 1, j + 1);
            scanf_s("%f", &m->data[i][j]);
        }
    }
}

// 输出矩阵
void printMatrix(Matrix m)
{
    for (uint8_t i = 0; i < m->row; i++)
    {
        for (uint8_t j = 0; j < m->column; j++)
        {
            printf("%8.2f ", m->data[i][j]);
        }
        printf("\n");
    }
}

// 计算矩阵转置
Matrix transposeMatrix(Matrix m)
{
    Matrix t = createMatrix(m->column, m->row);
    for (uint8_t i = 0; i < m->row; i++)
    {
        for (uint8_t j = 0; j < m->column; j++)
        {
            t->data[j][i] = m->data[i][j];
        }
    }
    return t;
}

// 矩阵乘法 (m1 * m2)
Matrix multiplyMatrix(Matrix m1, Matrix m2)
{
    if (m1->column != m2->row)
    {
        printf("矩阵无法相乘！\n");
        return NULL;
    }
    Matrix res = createMatrix(m1->row, m2->column);
    for (uint8_t i = 0; i < res->row; i++)
    {
        for (uint8_t j = 0; j < res->column; j++)
        {
            res->data[i][j] = 0;
            for (uint8_t k = 0; k < m1->column; k++)
            {
                res->data[i][j] += m1->data[i][k] * m2->data[k][j];
            }
        }
    }
    return res;
}

// 释放矩阵内存
void freeMatrix(Matrix m)
{
    for (uint8_t i = 0; i < m->row; i++)
    {
        free(m->data[i]);
    }
    free(m->data);
    free(m);
}

int main()
{
    uint8_t row, col;
    printf("请输入矩阵行数: ");
    scanf_s("%hhu", &row);
    printf("请输入矩阵列数: ");
    scanf_s("%hhu", &col);

    Matrix A = createMatrix(row, col);
    inputMatrix(A);

    printf("原矩阵:\n");
    printMatrix(A);

    Matrix AT = transposeMatrix(A);
    printf("转置矩阵:\n");
    printMatrix(AT);

    Matrix result = multiplyMatrix(A, AT);
    if (result != NULL)
    {
        printf("矩阵与其转置的乘积:\n");
        printMatrix(result);
        freeMatrix(result);
    }

    freeMatrix(A);
    freeMatrix(AT);

    return 0;
}
