#ifndef ENGINE_H
#define ENGINE_H

typedef struct {
    int *data;
    int size;
} Vector;

typedef struct {
    int n;
    int m;

    Vector *rows;
    Vector *cols;
} Problem;

typedef struct {
    int n;
    int m;
    int **cell;
} Matrix;

/* I/O */
Problem load_problem(const char *filename);
void save_answer(const char *filename, Matrix *mat);

/* solver */
Matrix solve_problem(Problem *p);

/* utility */
Matrix init_matrix(int n, int m);
void free_matrix(Matrix *mat);

#endif