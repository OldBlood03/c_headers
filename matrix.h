#ifndef MATRIX
#define MATRIX

#include <stdlib.h>
#include <assert.h>

#define MAX(x,y) ((x) > (y) ? (x) : (y))
#define MIN(x,y) ((x) < (y) ? (x) : (y))

#if __STDC_VERSION__ == 202311L
#define NO_DISCARD [[nodiscard]]
#else
#define NO_DISCARD
#endif

typedef struct {
    double *elems;
    unsigned int rows;
    unsigned int cols;
} mat_d;

//matrix creation
NO_DISCARD mat_d mat_d_eye(unsigned int dim);
NO_DISCARD mat_d mat_d_zero(unsigned int dim);
NO_DISCARD mat_d mat_d_diag(unsigned int dim, double elem);
NO_DISCARD mat_d mat_d_full(unsigned int dim, double elem);

//common operations
NO_DISCARD mat_d mat_d_add(mat_d left, mat_d right);
NO_DISCARD mat_d mat_d_sub(mat_d left, mat_d right);
NO_DISCARD mat_d mat_d_mul(mat_d left, mat_d right);
NO_DISCARD mat_d mat_d_mul_elems(mat_d left, mat_d right);

NO_DISCARD mat_d mat_d_transpose(mat_d);
NO_DISCARD mat_d mat_d_broadcast(mat_d m, unsigned int rows, unsigned int cols);

//common access
double  mat_d_at(mat_d m, unsigned int row, unsigned int col);
mat_d mat_d_row_view(mat_d m, unsigned int row);
NO_DISCARD mat_d mat_d_row(mat_d m, unsigned int row);
NO_DISCARD mat_d mat_d_col(mat_d m, unsigned int col);

//linalg
//sum along an axis
NO_DISCARD mat_d mat_d_sum_axis(mat_d m, unsigned int axis);
NO_DISCARD mat_d mat_d_mean_axis(mat_d m, unsigned int axis);
double mat_d_sum(mat_d);
double mat_d_mean(mat_d);

//special operations
NO_DISCARD mat_d mat_d_map(mat_d m, double(*func)(double));

void mat_d_free(mat_d m);

#ifdef MATRIX_IMPL

static inline mat_d mat_d_calloc(unsigned int rows, unsigned int cols) {
    mat_d m;
    m.rows = rows;
    m.cols = cols;
    m.elems = (double*)calloc((size_t)rows * (size_t)cols, sizeof(double));
    assert(m.elems && "allocation of matrix failed");
    return m;
}

// --- Matrix Creation ---

NO_DISCARD mat_d mat_d_eye(unsigned int dim) {
    mat_d m = mat_d_calloc(dim, dim);
    for (unsigned int i = 0; i < dim; ++i) {
        m.elems[i * dim + i] = 1.0;
    }
    return m;
}

NO_DISCARD mat_d mat_d_zero(unsigned int dim) {
    return mat_d_calloc(dim, dim);
}

NO_DISCARD mat_d mat_d_diag(unsigned int dim, double elem) {
    mat_d m = mat_d_calloc(dim, dim);
    if (m.elems) {
        for (unsigned int i = 0; i < dim; ++i) {
            m.elems[i * dim + i] = elem;
        }
    }
    return m;
}

NO_DISCARD mat_d mat_d_full(unsigned int dim, double elem) {
    mat_d m = mat_d_calloc(dim, dim);
    if (m.elems) {
        for (unsigned int i = 0; i < dim * dim; ++i) {
            m.elems[i] = elem;
        }
    }
    return m;
}


// --- Common Operations ---

NO_DISCARD mat_d mat_d_add(mat_d left, mat_d right) {
    assert(left.rows == right.rows); 
    assert(left.cols == right.cols);
    assert(left.elems != NULL);
    assert(right.elems != NULL);

    mat_d res = mat_d_calloc(left.rows, left.cols);
    unsigned int total_elems = left.rows * left.cols;

    for (unsigned int i = 0; i < total_elems; ++i) {
        res.elems[i] = left.elems[i] + right.elems[i];
    }
    return res;
}

NO_DISCARD mat_d mat_d_sub(mat_d left, mat_d right) {
    assert(left.rows == right.rows); 
    assert(left.cols == right.cols);
    assert(left.elems != NULL);
    assert(right.elems != NULL);

    mat_d res = mat_d_calloc(left.rows, left.cols);
    unsigned int total_elems = left.rows * left.cols;

    for (unsigned int i = 0; i < total_elems; ++i) {
        res.elems[i] = left.elems[i] - right.elems[i];
    }
    return res;
}

NO_DISCARD mat_d mat_d_mul(mat_d left, mat_d right) {
    assert(left.rows == right.cols);
    assert(left.elems != NULL);
    assert(right.elems != NULL);

    mat_d res = mat_d_calloc(left.rows, right.cols);

    for (unsigned int i = 0; i < left.rows; ++i) {
        for (unsigned int j = 0; j < right.cols; ++j) {
            double sum = 0.0;
            for (unsigned int k = 0; k < left.cols; ++k) {
                sum += left.elems[i * left.cols + k] * right.elems[k * right.cols + j];
            }
            res.elems[i * right.cols + j] = sum;
        }
    }
    return res;
}

NO_DISCARD mat_d mat_d_mul_elems(mat_d left, mat_d right)
{
    assert(left.rows == right.rows); 
    assert(left.cols == right.cols);
    assert(left.elems != NULL);
    assert(right.elems != NULL);

    mat_d res = mat_d_calloc(left.rows, left.cols);
    unsigned int total_elems = left.rows * left.cols;

    for (unsigned int i = 0; i < total_elems; ++i) {
        res.elems[i] = left.elems[i] * right.elems[i];
    }
    return res;
}

NO_DISCARD mat_d mat_d_transpose(mat_d m) {
    assert(m.elems != NULL);
    mat_d res = mat_d_calloc(m.cols, m.rows);
    for (unsigned int i = 0; i < m.rows; ++i) {
        for (unsigned int j = 0; j < m.cols; ++j) {
            res.elems[j * m.rows + i] = m.elems[i * m.cols + j];
        }
    }
    return res;
}


NO_DISCARD mat_d mat_d_broadcast(mat_d m, unsigned int rows, unsigned int cols)
{
    assert(m.elems != NULL);
    assert((m.cols == cols || m.cols == 1) && "unable to broadcast mat_d");
    assert((m.rows == rows || m.rows == 1) && "unable to broadcast mat_d");
    assert(rows != 0);
    assert(cols != 0);

    unsigned int new_rows = MAX(rows, m.rows);
    unsigned int new_cols = MAX(cols, m.cols);

    unsigned int old_rows = MIN(rows, m.rows);
    unsigned int old_cols = MIN(cols, m.cols);

    mat_d new_mat = mat_d_calloc(new_rows, new_cols);
    for (unsigned int ni = 0; ni < new_rows; ni++)
    {
        for (unsigned int nj = 0; nj < new_rows; nj++)
        {
            new_mat.elems[ni * new_cols + nj] = m.elems[(ni % old_rows) * old_cols + (nj % old_cols)];
        }
    }
    
    return new_mat;
}

// --- Common Access ---

double mat_d_at(mat_d m, unsigned int row, unsigned int col) {
    assert(row < m.rows); 
    assert(col < m.cols);
    assert(m.elems != NULL);

    return m.elems[row * m.cols + col];
}

mat_d mat_d_row_view(mat_d m, unsigned int row) {
    assert(row < m.rows);
    assert(m.elems != NULL);

    return (mat_d)
    {
        .rows = 1,
        .cols = m.cols,
        .elems = &m.elems[row * m.cols]
    };
}

NO_DISCARD mat_d mat_d_row(mat_d m, unsigned int row) {
    assert(row < m.rows);
    assert(m.elems != NULL);

    mat_d new_row = mat_d_calloc(1, m.cols);
    for(unsigned int j = 0; j < m.cols; ++j) {
        new_row.elems[j] = m.elems[row * m.cols + j];
    }
    return new_row;
}

NO_DISCARD mat_d mat_d_col(mat_d m, unsigned int col) {
    assert(col < m.rows);
    assert(m.elems != NULL);

    mat_d new_col = mat_d_calloc(m.rows, 1);
    for(unsigned int j = 0; j < m.rows; ++j) {
        new_col.elems[j] = m.elems[j * m.cols + col];
    }
    return new_col;
}


// --- Linear Algebra / Reductions ---

NO_DISCARD mat_d mat_d_sum_axis(mat_d m, unsigned int axis) {
    assert((axis == 0 || axis == 1) && "only axis == 0 and axis == 1 supported");
    assert(m.elems != NULL);
    mat_d res;

    if (axis == 0) {
        res = mat_d_calloc(1, m.cols);
        for (unsigned int j = 0; j < m.cols; ++j) {
            for (unsigned int i = 0; i < m.rows; ++i) {
                res.elems[j] += m.elems[i * m.cols + j];
            }
        }
    } else if (axis == 1){
        res = mat_d_calloc(m.rows, 1);
        for (unsigned int i = 0; i < m.rows; ++i) {
            for (unsigned int j = 0; j < m.cols; ++j) {
                res.elems[i] += m.elems[i * m.cols + j];
            }
        }
    }
    return res;
}

NO_DISCARD mat_d mat_d_mean_axis(mat_d m, unsigned int axis) {
    assert(m.elems != NULL);
    mat_d res = mat_d_sum_axis(m, axis);
    unsigned int div = (axis == 0) ? m.rows : m.cols;
    unsigned int total_elems = res.rows * res.cols;

    for(unsigned int i = 0; i < total_elems; ++i) {
        res.elems[i] /= div;
    }
    return res;
}

double mat_d_sum(mat_d m) {
    assert(m.elems != NULL);
    double sum = 0.0;
    unsigned int total_elems = m.rows * m.cols;
    for (unsigned int i = 0; i < total_elems; ++i) {
        sum += m.elems[i];
    }
    return sum;
}

double mat_d_mean(mat_d m) {
    assert(m.elems != NULL);
    unsigned int total_elems = m.rows * m.cols;
    if (total_elems == 0) return 0.0;
    return mat_d_sum(m) / total_elems;
}

NO_DISCARD mat_d mat_d_map(mat_d m, double(*func)(double))
{
    assert(m.elems != NULL);
    mat_d mapped_m = mat_d_calloc(m.rows, m.cols);
    for (unsigned int i = 0; i < m.rows; i++)
    {
        for (unsigned int j = 0; j < m.rows; j++)
        {
            mapped_m.elems[m.cols * i + j] = func(m.elems[m.cols * i + j]);
        }
    }

    return mapped_m;
}

// --- Memory Management ---

void mat_d_free(mat_d m) {
    assert(m.elems != NULL && "attempting to free NULL");
    free(m.elems);
}
#endif

#endif //MATRIX
