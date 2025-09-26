FROM gcc:12.2.0

# Устанавливаем зависимости
RUN apt-get update && apt-get install -y \
    doxygen \
    graphviz \
    valgrind \
    && rm -rf /var/lib/apt/lists/*

# Создаем рабочую директорию
WORKDIR /app

# Копируем исходные файлы
COPY src/ ./src/
COPY Makefile ./
COPY Doxyfile ./

# Компилируем приложения
RUN make main test

# Генерируем документацию
RUN doxygen Doxyfile

# Запускаем тесты при старте контейнера
CMD ["./test"]
