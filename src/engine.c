#include "engine.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cJSON.h"


static char *read_file(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) return NULL;

    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    rewind(fp);

    char *buffer = malloc(size + 1);
    fread(buffer, 1, size, fp);
    buffer[size] = '\0';

    fclose(fp);
    return buffer;
}

Matrix init_matrix(int n, int m) {
    Matrix mat;
    mat.n = n;
    mat.m = m;

    mat.cell = malloc(n * sizeof(int*));

    for(int i = 0; i < n; i++) {
        mat.cell[i] = malloc(m * sizeof(int));

        for(int j = 0; j < m; j++)
            mat.cell[i][j] = 0;
    }

    return mat;
}

void free_matrix(Matrix *mat) {
    for(int i = 0; i < mat->n; i++)
        free(mat->cell[i]);

    free(mat->cell);
}

Problem load_problem(const char *filename) {
    Problem p;

    char *text = read_file(filename);
    cJSON *json = cJSON_Parse(text);

    p.n = cJSON_GetObjectItem(json, "n")->valueint;
    p.m = cJSON_GetObjectItem(json, "m")->valueint;

    p.rows = malloc(p.n * sizeof(Vector));
    p.cols = malloc(p.m * sizeof(Vector));

    cJSON *rows = cJSON_GetObjectItem(json, "rows");
    cJSON *cols = cJSON_GetObjectItem(json, "cols");

    for(int i = 0; i < p.n; i++) {
        cJSON *arr = cJSON_GetArrayItem(rows,i);
        int size = cJSON_GetArraySize(arr);

        p.rows[i].size = size;
        p.rows[i].data = malloc(size*sizeof(int));

        for(int j=0;j<size;j++)
            p.rows[i].data[j] = cJSON_GetArrayItem(arr,j)->valueint;
    }

    for(int i = 0; i < p.m; i++) {
        cJSON *arr = cJSON_GetArrayItem(cols,i);
        int size = cJSON_GetArraySize(arr);

        p.cols[i].size = size;
        p.cols[i].data = malloc(size*sizeof(int));

        for(int j = 0; j < size; j++)
            p.cols[i].data[j] = cJSON_GetArrayItem(arr,j)->valueint;
    }

    cJSON_Delete(json);
    free(text);

    return p;
}

Matrix solve_problem(Problem *p)
{
    Matrix mat = init_matrix(p->n, p->m);


    
    return mat;
}

void save_answer(const char *filename, Matrix *mat) {
    FILE *fp = fopen(filename, "w");

    fprintf(fp, "{\n");
    fprintf(fp, "  \"n\": %d,\n", mat->n);
    fprintf(fp, "  \"m\": %d,\n", mat->m);

    fprintf(fp, "  \"matrix\": [\n");

    for(int i = 0; i < mat->n; i++) {
        fprintf(fp, "    [");

        for(int j = 0; j < mat->m; j++) {
            fprintf(fp, "%d", mat->cell[i][j]);

            if(j != mat->m - 1)
                fprintf(fp, ", ");
        }

        fprintf(fp, "]");

        if(i != mat->n - 1)
            fprintf(fp, ",");

        fprintf(fp, "\n");
    }

    fprintf(fp, "  ]\n");
    fprintf(fp, "}\n");

    fclose(fp);
}

int main() {
    Problem p = load_problem("problem/problem.json");

    Matrix ans = solve_problem(&p);

    save_answer("answer/answer_matrix.json",&ans);

    free_matrix(&ans);

    return 0;
}