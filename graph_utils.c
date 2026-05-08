#include<stdlib.h>

#include"errors.h"


int init_matrix(int* **matrix, int v)
{
    int **temp = (int**)calloc(v, sizeof(int*));
    if (temp == NULL)
    {
        return ALLOCATION_MEMORY_ERROR;
    }
    for (int i = 0; i < v; i++)
    {
        temp[i] = (int*)calloc(v, sizeof(int));
        if (temp[i] == NULL)
        {
            for (int j = 0; j < i; j++)
            {
                free(temp[j]);
            }
            free(temp);
            return ALLOCATION_MEMORY_ERROR;
        }
    }
    *matrix = temp;
    return 0;
}


void is_acyclic(int **matrix, int v, int max_v, int *visited, int *res)
{
    visited[v] = 1;
    
    if (*res == 1)
    {
        return;
    }
    for (int i = 0; i < max_v; i++)
    {
        if (matrix[v][i] && visited[i] == 0 && *res == 0)
        {
            is_acyclic(matrix, i, max_v, visited, res);
        } else if (matrix[v][i] && visited[i] == 1) {
            *res = 1;
        }
    }
    visited[v] = 2;
    return;
}


void topological_sorting(int **matrix, int v, int max_v, int *visited, int* *order)
{
    visited[v] = 1;
    
    for (int i = 0; i < max_v; i++)
    {
        if (matrix[v][i] && visited[i] == 0)
        {
            topological_sorting(matrix, i, max_v, visited, order);
        }
    }
    **order = v;
    (*order)++;
}


void destroy_matrix(int **matrix, int v)
{
    for (int i = 0; i < v; i++)
    {
        free(matrix[i]);
    }
    free(matrix);
    matrix = NULL;
    return;
}