#ifndef MATRIX
#define MATRIX

#if __STDC_VERSION__ == 202311L
#define NO_DISCARD [[nodiscard]]
#else
#define NO_DISCARD
#endif

typedef struct {
    double *elems;
    int rows;
    int cols;
} mat_d;

//matrix creation
NO_DISCARD mat_d mat_d_eye(int dim);
NO_DISCARD mat_d mat_d_zero(int dim);
NO_DISCARD mat_d mat_d_diag(int dim, double elem);
NO_DISCARD mat_d mat_d_full(int dim, double elem);


//common operations
NO_DISCARD mat_d mat_d_add(mat_d left, mat_d right);
NO_DISCARD mat_d mat_d_sub(mat_d left, mat_d right);
NO_DISCARD mat_d mat_d_mul(mat_d left, mat_d right);
NO_DISCARD mat_d mat_d_transpose(mat_d);
NO_DISCARD mat_d mat_d_broadcast(mat_d);

//common access
double  mat_d_at(mat_d m, int row, int col);
mat_d mat_d_row_view(mat_d m, int row);
NO_DISCARD mat_d mat_d_row(mat_d m, int row);
NO_DISCARD mat_d mat_d_col(mat_d m, int col);

//linalg
//sum along an axis
NO_DISCARD mat_d mat_d_sum_axis(mat_d m, int axis);
NO_DISCARD mat_d mat_d_mean_axis(mat_d m, int axis);
double mat_d_sum(mat_d);
double mat_d_mean(mat_d);

//special operations
NO_DISCARD mat_d mat_d_map(mat_d m, double* (*func)(double));

void mat_d_free(mat_d m);

#ifdef MATRIX_IMPL

static inline mat_d mat_d_alloc(int rows, int cols) {
    mat_d m;
    m.rows = rows;
    m.cols = cols;
    m.elems = (double*)malloc(rows * cols * sizeof(double));
    assert(m.elems && "allocation of matrix failed");
    return m;
}

static inline mat_d mat_d_calloc(int rows, int cols) {
    mat_d m;
    m.rows = rows;
    m.cols = cols;
    m.elems = (double*)calloc(rows * cols, sizeof(double));
    assert(m.elems && "allocation of matrix failed");
    return m;
}

// --- Matrix Creation ---

NO_DISCARD mat_d mat_d_eye(int dim) {
    mat_d m = mat_d_calloc(dim, dim);
    for (int i = 0; i < dim; ++i) {
        m.elems[i * dim + i] = 1.0;
    }
    return m;
}

NO_DISCARD mat_d mat_d_zero(int dim) {
    return mat_d_calloc(dim, dim);
}

NO_DISCARD mat_d mat_d_diag(int dim, double elem) {
    mat_d m = mat_d_calloc(dim, dim);
    if (m.elems) {
        for (int i = 0; i < dim; ++i) {
            m.elems[i * dim + i] = elem;
        }
    }
    return m;
}

NO_DISCARD mat_d mat_d_full(int dim, double elem) {
    mat_d m = mat_d_alloc(dim, dim);
    if (m.elems) {
        for (int i = 0; i < dim * dim; ++i) {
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

    mat_d res = mat_d_alloc(left.rows, left.cols);
    int total_elems = left.rows * left.cols;

    for (int i = 0; i < total_elems; ++i) {
        res.elems[i] = left.elems[i] + right.elems[i];
    }
    return res;
}

NO_DISCARD mat_d mat_d_sub(mat_d left, mat_d right) {
    assert(left.rows == right.rows); 
    assert(left.cols == right.cols);
    assert(left.elems != NULL);
    assert(right.elems != NULL);

    mat_d res = mat_d_alloc(left.rows, left.cols);
    int total_elems = left.rows * left.cols;

    for (int i = 0; i < total_elems; ++i) {
        res.elems[i] = left.elems[i] - right.elems[i];
    }
    return res;
}

NO_DISCARD mat_d mat_d_mul(mat_d left, mat_d right) {
    assert(left.rows == right.cols);
    assert(left.elems != NULL);
    assert(right.elems != NULL);

    mat_d res = mat_d_calloc(left.rows, right.cols);

    for (int i = 0; i < left.rows; ++i) {
        for (int j = 0; j < right.cols; ++j) {
            double sum = 0.0;
            for (int k = 0; k < left.cols; ++k) {
                sum += left.elems[i * left.cols + k] * right.elems[k * right.cols + j];
            }
            res.elems[i * right.cols + j] = sum;
        }
    }
    return res;
}

NO_DISCARD mat_d mat_d_transpose(mat_d m) {
    assert(left.elems != NULL);
    mat_d res = mat_d_alloc(m.cols, m.rows);
    for (int i = 0; i < m.rows; ++i) {
        for (int j = 0; j < m.cols; ++j) {
            res.elems[j * m.rows + i] = m.elems[i * m.cols + j];
        }
    }
    return res;
}


// --- Common Access ---

double mat_d_at(mat_d m, int row, int col) {
    assert(row >= 0 && row < m.rows && col >= 0 && col < m.cols);
    return m.elems[row * m.cols + col];
}

mat_d mat_d_row_view(mat_d m, int row) {
    assert(row >= 0 && row < m.rows);
    assert(m.elems != NULL);

    return (mat_d)
    {
        .rows = 1;
        .cols = m.cols;
        .elems = &m.elems[row * m.cols];
    }
}

NO_DISCARD mat_d mat_d_row(mat_d m, int row) {
    assert(row >= 0 && row < m.rows);
    assert(m.elems != NULL);

    mat_d new_row = mat_d_alloc(1, m.cols);
    for(int j = 0; j < m.cols; ++j) {
        new_row[j] = m.elems[row * m.cols + j];
    }
    return new_row;
}

NO_DISCARD mat_d mat_d_col(mat_d m, int col) {
    assert(row >= 0 && row < m.rows);
    assert(m.elems != NULL);

    mat_d new_col = mat_d_alloc(m.rows, 1);
    for(int j = 0; j < m.rows; ++j) {
        new_col[j] = m.elems[j * m.cols + col];
    }
    return new_row;
}


// --- Linear Algebra / Reductions ---

NO_DISCARD mat_d mat_d_sum_axis(mat_d m, int axis) {
    assert(axis == 0 || axis == 1 && "only axis == 0 and axis == 1 supported");
    assert(m.elems != NULL);
    mat_d res;

    if (axis == 0) {
        res = mat_d_calloc(1, m.cols);
        for (int j = 0; j < m.cols; ++j) {
            for (int i = 0; i < m.rows; ++i) {
                res.elems[j] += m.elems[i * m.cols + j];
            }
        }
    } else if (axis == 1){
        res = mat_d_calloc(m.rows, 1);
        for (int i = 0; i < m.rows; ++i) {
            for (int j = 0; j < m.cols; ++j) {
                res.elems[i] += m.elems[i * m.cols + j];
            }
        }
    }
    return res;
}

NO_DISCARD mat_d mat_d_mean_axis(mat_d m, int axis) {
    assert(m.elems != NULL);
    mat_d res = mat_d_sum_axis(m, axis);
    int div = (axis == 0) ? m.rows : m.cols;
    int total_elems = res.rows * res.cols;

    for(int i = 0; i < total_elems; ++i) {
        res.elems[i] /= div;
    }
    return res;
}

double mat_d_sum(mat_d m) {
    assert(m.elems != NULL);
    double sum = 0.0;
    int total_elems = m.rows * m.cols;
    for (int i = 0; i < total_elems; ++i) {
        sum += m.elems[i];
    }
    return sum;
}

double mat_d_mean(mat_d m) {
    assert(m.elems != NULL);
    int total_elems = m.rows * m.cols;
    if (total_elems == 0) return 0.0;
    return mat_d_sum(m) / total_elems;
}

// --- Memory Management ---

void mat_d_free(mat_d m) {
    assert(m.elems != NULL && "attempting to free NULL");
    free(m.elems);
}
#endif

#endif //MATRIX
