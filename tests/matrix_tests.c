#define MATRIX_IMPL
#include "matrix.h"
#include "testing.h"
#include <stdlib.h>
#define EPSILON 1e-6

double map_add_one(double val);
void run_matrix_api_tests(void);

double map_add_one(double val) {
    return val + 1;
}

void run_matrix_api_tests(void) {
    // ==========================================
    // 1. Matrix Creation & Common Access Tests
    // ==========================================
    
    mat_d m_eye = mat_d_eye(2);
    mat_d m_zero = mat_d_zero(3);
    mat_d m_diag = mat_d_diag(2, 5.0);
    mat_d m_full = mat_d_full(2, 7.5);

    // Access tests (mat_d_at returns a double, so no memory leak here)
    should_approximate(mat_d_at(m_eye, 0, 0), 1.0, EPSILON);
    should_approximate(mat_d_at(m_eye, 0, 1), 0.0, EPSILON);
    should_approximate(mat_d_at(m_zero, 1, 1), 0.0, EPSILON);
    should_approximate(mat_d_at(m_diag, 1, 1), 5.0, EPSILON);
    should_approximate(mat_d_at(m_full, 0, 1), 7.5, EPSILON);

    // Access Out-Of-Bounds assertions
    should_assert(mat_d_at(m_eye, 5, 5));
    should_assert(mat_d_at(m_eye, (unsigned int)-1, 0));


    // ==========================================
    // 2. Common Operations Tests
    // ==========================================
    
    mat_d m_add = mat_d_add(m_eye, m_full);
    should_approximate(mat_d_at(m_add, 0, 0), 8.5, EPSILON); 
    mat_d_free(m_add);

    mat_d m_sub = mat_d_sub(m_full, m_diag);
    should_approximate(mat_d_at(m_sub, 0, 0), 2.5, EPSILON); 
    mat_d_free(m_sub);

    mat_d m_mul = mat_d_mul(m_eye, m_full); 
    should_approximate(mat_d_at(m_mul, 0, 0), 7.5, EPSILON);
    mat_d_free(m_mul);

    mat_d m_trans = mat_d_transpose(m_full);
    should_approximate(mat_d_at(m_trans, 1, 0), 7.5, EPSILON); 
    mat_d_free(m_trans);

    // Dimension mismatch assertions (capturing return to satisfy NO_DISCARD)
    mat_d bad_mat;
    should_assert((bad_mat = mat_d_add(m_eye, m_zero), mat_d_free(bad_mat))); 
    should_assert((bad_mat = mat_d_mul(m_eye, m_zero), mat_d_free(bad_mat))); 


    // ==========================================
    // 3. Structural Access Tests
    // ==========================================
    
    mat_d m_row = mat_d_row(m_full, 0);
    should_approximate(mat_d_at(m_row, 0, 0), 7.5, EPSILON);
    mat_d_free(m_row);

    mat_d m_col = mat_d_col(m_full, 1);
    should_approximate(mat_d_at(m_col, 0, 0), 7.5, EPSILON);
    mat_d_free(m_col);

    // mat_d_row_view returns a matrix view; freeing it depending on your memory model
    mat_d m_row_view = mat_d_row_view(m_full, 1);
    should_approximate(mat_d_at(m_row_view, 0, 0), 7.5, EPSILON);

    // Structural Out-Of-Bounds assertion
    should_assert((bad_mat = mat_d_row(m_full, 99), mat_d_free(bad_mat)));
    // ==========================================
    // 4. Linear Algebra Tests
    // ==========================================
    
    // Axis operations
    mat_d m_sum_axis = mat_d_sum_axis(m_eye, 0);
    should_approximate(mat_d_at(m_sum_axis, 0, 0), 1.0, EPSILON);
    mat_d_free(m_sum_axis);

    mat_d m_mean_axis = mat_d_mean_axis(m_full, 0);
    should_approximate(mat_d_at(m_mean_axis, 0, 0), 7.5, EPSILON);
    mat_d_free(m_mean_axis);

    // Aggregates returning doubles
    should_approximate(mat_d_sum(m_eye), 2.0, EPSILON); 
    should_approximate(mat_d_mean(m_full), 7.5, EPSILON);

    // Invalid axis assertion
    should_assert((bad_mat = mat_d_sum_axis(m_eye, (unsigned int)-1), mat_d_free(bad_mat))); 


    mat_d m_mapped = mat_d_map(m_zero, map_add_one);
    should_approximate(mat_d_at(m_mapped, 0, 0), 1.0, EPSILON);
    should_approximate(mat_d_at(m_mapped, 2, 2), 1.0, EPSILON); 
    mat_d_free(m_mapped);


    mat_d mat_broad = mat_d_broadcast(m_row_view, 2, m_row_view.cols);
    for (unsigned int i = 0; i < mat_broad.rows; i++)
    {
        should_approximate(mat_d_at(mat_broad, 0, i), mat_d_at(mat_broad, 1, i), EPSILON);
    }
    mat_d_free(mat_broad);
    should_assert((bad_mat = mat_d_broadcast(m_row_view, m_row_view.cols, 3)));
    // ==========================================
    // 6. Base Setup Cleanup
    // ==========================================
    
    mat_d_free(m_eye);
    mat_d_free(m_zero);
    mat_d_free(m_diag);
    mat_d_free(m_full);
}

int main(void)
{
    run_matrix_api_tests();
    return 0;
}
