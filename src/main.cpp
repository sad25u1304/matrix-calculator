#include "matrix.h"
#include <iostream>

int main() {
    try {
        std::cout << "=== Тестирование создания матрицы ===" << std::endl;
        
        // Создаем матрицу 3x3
        Matrix A = create_matrix(3, 3);
        std::cout << "Матрица A создана: " << A.rows << "x" << A.cols << std::endl;
        
        // Заполняем тестовыми данными
        A.data[0][0] = 1.0; A.data[0][1] = 2.0; A.data[0][2] = 3.0;
        A.data[1][0] = 4.0; A.data[1][1] = 5.0; A.data[1][2] = 6.0;
        A.data[2][0] = 7.0; A.data[2][1] = 8.0; A.data[2][2] = 9.0;
        
        std::cout << "Содержимое матрицы A:" << std::endl;
        print_matrix(A);
        
        // Тестируем освобождение памяти
        free_matrix(A);
        std::cout << "Память матрицы A освобождена" << std::endl;
        
        // Тестируем обработку ошибок
        std::cout << "\n=== Тестирование обработки ошибок ===" << std::endl;
        try {
            Matrix invalid = create_matrix(-1, 5);  // Должно бросить исключение
        } catch (const std::exception& e) {
            std::cout << "Поймано исключение: " << e.what() << std::endl;
        }
        
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
