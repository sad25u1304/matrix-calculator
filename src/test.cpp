#include "matrix.h"
#include <iostream>
#include <cassert>
#include <cmath>

void test_create_matrix() {
    std::cout << "Тест создания матрицы... ";
    Matrix m = create_matrix(2, 3);
    assert(m.rows == 2);
    assert(m.cols == 3);
    assert(m.data != nullptr);
    
    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            assert(m.data[i][j] == 0.0);
        }
    }
    free_matrix(m);
    std::cout << "ПРОЙДЕН ✓" << std::endl;
}

void test_matrix_addition() {
    std::cout << "Тест сложения матриц... ";
    
    double dataA[] = {1, 2, 3, 4};
    double dataB[] = {5, 6, 7, 8};
    
    Matrix A = matrix_from_array(dataA, 2, 2);
    Matrix B = matrix_from_array(dataB, 2, 2);
    Matrix C = matrix_add(A, B);
    
    assert(C.data[0][0] == 6.0);
    assert(C.data[0][1] == 8.0);
    assert(C.data[1][0] == 10.0);
    assert(C.data[1][1] == 12.0);
    
    free_matrix(A);
    free_matrix(B);
    free_matrix(C);
    std::cout << "ПРОЙДЕН ✓" << std::endl;
}

void test_matrix_multiplication() {
    std::cout << "Тест умножения матриц... ";
    
    double dataA[] = {1, 2, 3, 4};
    double dataB[] = {2, 0, 1, 2};
    
    Matrix A = matrix_from_array(dataA, 2, 2);
    Matrix B = matrix_from_array(dataB, 2, 2);
    Matrix C = matrix_multiply(A, B);
    
    assert(C.data[0][0] == 4.0);
    assert(C.data[0][1] == 4.0);
    assert(C.data[1][0] == 10.0);
    assert(C.data[1][1] == 8.0);
    
    free_matrix(A);
    free_matrix(B);
    free_matrix(C);
    std::cout << "ПРОЙДЕН ✓" << std::endl;
}

void test_matrix_transpose() {
    std::cout << "Тест транспонирования... ";
    
    double data[] = {1, 2, 3, 4, 5, 6};
    Matrix original = matrix_from_array(data, 2, 3);
    Matrix transposed = matrix_transpose(original);
    
    assert(transposed.rows == 3);
    assert(transposed.cols == 2);
    assert(transposed.data[0][0] == 1.0);
    assert(transposed.data[0][1] == 4.0);
    assert(transposed.data[1][0] == 2.0);
    assert(transposed.data[1][1] == 5.0);
    assert(transposed.data[2][0] == 3.0);
    assert(transposed.data[2][1] == 6.0);
    
    free_matrix(original);
    free_matrix(transposed);
    std::cout << "ПРОЙДЕН ✓" << std::endl;
}

void test_error_handling() {
    std::cout << "Тест обработки ошибок... ";
    
    try {
        Matrix invalid = create_matrix(-1, 5);
        assert(false);
    } catch (const std::exception& e) {
    }
    
    Matrix A = create_matrix(2, 2);
    Matrix B = create_matrix(3, 3);
    
    try {
        Matrix C = matrix_add(A, B);
        assert(false);
    } catch (const std::exception& e) {
    }
    
    free_matrix(A);
    free_matrix(B);
    std::cout << "ПРОЙДЕН ✓" << std::endl;
}

void test_matrix_normalize() {
    std::cout << "Тест нормализации матрицы... ";
    
    // Тест 1: Нормальная матрица
    double data[] = {1.0, 2.0, 3.0, 4.0, 5.0, 10.0};
    Matrix original = matrix_from_array(data, 2, 3);
    Matrix normalized = matrix_normalize(original);
    
    // Проверяем что значения в диапазоне [0, 1]
    for (int i = 0; i < normalized.rows; i++) {
        for (int j = 0; j < normalized.cols; j++) {
            assert(normalized.data[i][j] >= 0.0 && normalized.data[i][j] <= 1.0);
        }
    }
    
    // Проверяем конкретные значения (min=1, max=10 -> диапазон=9)
    assert(fabs(normalized.data[0][0] - 0.0) < 1e-10);
    assert(fabs(normalized.data[0][1] - 0.111111) < 1e-5);
    assert(fabs(normalized.data[1][2] - 1.0) < 1e-10);
    
    free_matrix(original);
    free_matrix(normalized);
    
    // Тест 2: Матрица с отрицательными числами
    double data_neg[] = {-5.0, 0.0, 5.0, 10.0};
    Matrix orig_neg = matrix_from_array(data_neg, 2, 2);
    Matrix norm_neg = matrix_normalize(orig_neg);
    
    assert(fabs(norm_neg.data[0][0] - 0.0) < 1e-10);
    assert(fabs(norm_neg.data[0][1] - 0.333333) < 1e-5);
    assert(fabs(norm_neg.data[1][1] - 1.0) < 1e-10);
    
    free_matrix(orig_neg);
    free_matrix(norm_neg);
    
    // Тест 3: Обработка ошибок - все элементы одинаковы
    double data_equal[] = {3.0, 3.0, 3.0, 3.0};
    Matrix equal_matrix = matrix_from_array(data_equal, 2, 2);
    
    try {
        Matrix norm_equal = matrix_normalize(equal_matrix);
        assert(false);
    } catch (const std::exception& e) {
    }
    
    free_matrix(equal_matrix);
    
    std::cout << "ПРОЙДЕН ✓" << std::endl;
}

int main() {
    std::cout << "=== ЗАПУСК ТЕСТОВ ===" << std::endl;
    
    try {
        test_create_matrix();
        test_matrix_addition();
        test_matrix_multiplication();
        test_matrix_transpose();
        test_error_handling();
        test_matrix_normalize();
        
        std::cout << "=== ВСЕ ТЕСТЫ ПРОЙДЕНЫ УСПЕШНО! ===" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "ТЕСТ ПРОВАЛЕН: " << e.what() << std::endl;
        return 1;
    }
}
