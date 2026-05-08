#include<stdio.h>

#include"errors.h"


int input_dimensions(int *v)
{
    char c;
    if (scanf("%d%c", v, &c) != 2 || c != '\n' || *v <= 0)
    {
        while(getchar() != '\n');
        return INCORRECT_DATA_FORMAT;
    }
    (*v)--;
    return 0;
}


int input_edge(int *v1, int *v2, int *weight, int *max_v)
{
    char c;
    if (scanf("%d %d %d%c", v1, v2, weight, &c) != 4 || c != '\n')
    {
        while(getchar() != '\n');
        return INCORRECT_DATA_FORMAT;
    }
    if (*v1 < 1 || *v1 > *max_v || *v2 < 1 || *v2 > *max_v)
    {
        return INCORRECT_DATA_FORMAT;
    }
    (*v1)--; 
    (*v2)--;
    return 0;
}


void output_matrix(int **matrix, int n, int m)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            printf("%3d", matrix[i][j]);
            if (j != m - 1)
            {
                printf(" ");
            }
        }
        if (i != n - 1)
        {
            printf("\n");
        }
    }
}