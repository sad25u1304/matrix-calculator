#include "matrix.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>
/**
 * @brief Нормализует матрицу, приводя значения к диапазону [0, 1]
 * @param m Исходная матрица
 * @return Нормализованная матрица
 * @exception std::invalid_argument Если матрица пустая или все элементы равны
 */
Matrix matrix_normalize(Matrix m) {
    if (m.data == nullptr || m.rows <= 0 || m.cols <= 0) {
        throw std::invalid_argument("Matrix is empty");
    }
    
    // Находим минимальный и максимальный элементы
    double min_val = m.data[0][0];
    double max_val = m.data[0][0];
    
    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            if (m.data[i][j] < min_val) {
                min_val = m.data[i][j];
            }
            if (m.data[i][j] > max_val) {
                max_val = m.data[i][j];
            }
        }
    }
    
    // Проверяем случай, когда все элементы одинаковы
    if (min_val == max_val) {
        throw std::invalid_argument("All matrix elements are equal, cannot normalize");
    }
    
    // Создаем новую матрицу для результата
    Matrix result = create_matrix(m.rows, m.cols);
    double range = max_val - min_val;
    
    // Нормализуем элементы
    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            result.data[i][j] = (m.data[i][j] - min_val) / range;
        }
    }
    
    return result;
}

/**
 * @brief Создает новую матрицу заданного размера
 * @param rows Количество строк (должно быть > 0)
 * @param cols Количество столбцов (должно быть > 0)
 * @return Созданная матрица с нулевыми элементами
 * @exception std::invalid_argument Если rows или cols <= 0
 * @exception std::bad_alloc Если не удалось выделить память
 */
Matrix create_matrix(int rows, int cols) {
    if (rows <= 0 || cols <= 0) {
        throw std::invalid_argument("Matrix dimensions must be positive");
    }
    
    Matrix mat;
    mat.rows = rows;
    mat.cols = cols;
    
    mat.data = new double*[rows];
    if (mat.data == nullptr) {
        throw std::bad_alloc();
    }
    
    for (int i = 0; i < rows; i++) {
        mat.data[i] = new double[cols];
        if (mat.data[i] == nullptr) {
            for (int j = 0; j < i; j++) {
                delete[] mat.data[j];
            }
            delete[] mat.data;
            throw std::bad_alloc();
        }
        
        for (int j = 0; j < cols; j++) {
            mat.data[i][j] = 0.0;
        }
    }
    
    return mat;
}

/**
 * @brief Освобождает память, занятую матрицей
 * @param m Матрица, память которой нужно освободить
 */
void free_matrix(Matrix m) {
    if (m.data == nullptr) {
        return;
    }
    
    for (int i = 0; i < m.rows; i++) {
        if (m.data[i] != nullptr) {
            delete[] m.data[i];
        }
    }
    
    delete[] m.data;
    m.data = nullptr;
}

/**
 * @brief Выводит матрицу в консоль в форматированном виде
 * @param m Матрица для вывода
 */
void print_matrix(Matrix m) {
    if (m.data == nullptr || m.rows <= 0 || m.cols <= 0) {
        std::cout << "[Пустая матрица]" << std::endl;
        return;
    }
    
    std::cout << std::fixed << std::setprecision(2);
    
    for (int i = 0; i < m.rows; i++) {
        std::cout << "[ ";
        for (int j = 0; j < m.cols; j++) {
            std::cout << std::setw(6) << m.data[i][j] << " ";
        }
        std::cout << "]" << std::endl;
    }
}

/**
 * @brief Создает матрицу из одномерного массива
 * @param data Указатель на массив данных
 * @param rows Количество строк
 * @param cols Количество столбцов
 * @return Матрица, заполненная данными из массива
 */
Matrix matrix_from_array(double* data, int rows, int cols) {
    Matrix mat = create_matrix(rows, cols);
    
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            mat.data[i][j] = data[i * cols + j];
        }
    }
    
    return mat;
}

/**
 * @brief Складывает две матрицы
 * @param a Первая матрица
 * @param b Вторая матрица
 * @return Результат сложения a + b
 * @exception std::invalid_argument Если размеры матриц не совпадают
 */
Matrix matrix_add(Matrix a, Matrix b) {
    if (a.rows != b.rows || a.cols != b.cols) {
        throw std::invalid_argument("Matrix dimensions must match for addition");
    }
    
    Matrix result = create_matrix(a.rows, a.cols);
    
    for (int i = 0; i < a.rows; i++) {
        for (int j = 0; j < a.cols; j++) {
            result.data[i][j] = a.data[i][j] + b.data[i][j];
        }
    }
    
    return result;
}

/**
 * @brief Умножает две матрицы
 * @param a Первая матрица (размер M×N)
 * @param b Вторая матрица (размер N×K)
 * @return Результат умножения a × b (размер M×K)
 * @exception std::invalid_argument Если матрицы несовместимы для умножения
 */
Matrix matrix_multiply(Matrix a, Matrix b) {
    if (a.cols != b.rows) {
        throw std::invalid_argument(
            "Number of columns in A must equal number of rows in B for multiplication");
    }
    
    Matrix result = create_matrix(a.rows, b.cols);
    
    for (int i = 0; i < a.rows; i++) {
        for (int j = 0; j < b.cols; j++) {
            double sum = 0.0;
            for (int k = 0; k < a.cols; k++) {
                sum += a.data[i][k] * b.data[k][j];
            }
            result.data[i][j] = sum;
        }
    }
    
    return result;
}

/**
 * @brief Транспонирует матрицу
 * @param m Исходная матрица
 * @return Транспонированная матрица
 */
Matrix matrix_transpose(Matrix m) {
    Matrix result = create_matrix(m.cols, m.rows);
    
    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            result.data[j][i] = m.data[i][j];
        }
    }
    
    return result;
}
