#include "matrix.h"
#include <iostream>

int main() {
    try {
        std::cout << "=== Тестирование создания матрицы ===" << std::endl;
        
        Matrix A = create_matrix(3, 3);
        std::cout << "Матрица A создана: " << A.rows << "x" << A.cols << std::endl;
        
        A.data[0][0] = 1.0; A.data[0][1] = 2.0; A.data[0][2] = 3.0;
        A.data[1][0] = 4.0; A.data[1][1] = 5.0; A.data[1][2] = 6.0;
        A.data[2][0] = 7.0; A.data[2][1] = 8.0; A.data[2][2] = 9.0;
        
        std::cout << "Содержимое матрицы A:" << std::endl;
        print_matrix(A);
        free_matrix(A);
        
        std::cout << "\n=== Тестирование обработки ошибок ===" << std::endl;
        try {
            Matrix invalid = create_matrix(-1, 5);
        } catch (const std::exception& e) {
            std::cout << "Поймано исключение: " << e.what() << std::endl;
        }
        
        std::cout << "\n=== ИНДИВИДУАЛЬНОЕ ЗАДАНИЕ №20: НОРМАЛИЗАЦИЯ МАТРИЦЫ ===" << std::endl;
        
        double demo_data[] = {10.0, 20.0, 30.0, 40.0, 50.0, 100.0};
        Matrix demo_original = matrix_from_array(demo_data, 2, 3);
        Matrix demo_normalized = matrix_normalize(demo_original);
        
        std::cout << "Исходная матрица:" << std::endl;
        print_matrix(demo_original);
        
        std::cout << "Нормализованная матрица (диапазон [0, 1]):" << std::endl;
        print_matrix(demo_normalized);
        
        free_matrix(demo_original);
        free_matrix(demo_normalized);
        
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
