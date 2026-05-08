#ifndef GRAPH_UTILS_H
#define GRAPH_UTILS_H


int init_matrix(int* **matrix, int v);
void is_acyclic(int **matrix, int v, int max_v, int *visited, int *res);
void topological_sorting(int **matrix, int v, int max_v, int *visited, int* *order);
void destroy_matrix(int **matrix, int v);


#endif