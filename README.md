# CSV Median Calculator

Консольное приложение на C++23 для расчёта инкрементальной медианы цен из CSV-файлов с биржевыми данными (level и trade).

Программа читает CSV-файлы из указанной директории, объединяет их по временной метке receive_ts, вычисляет медиану цены при поступлении каждой новой записи и сохраняет изменения медианы в выходной CSV-файл. Запись в выходной файл производится только тогда, когда значение медианы изменилось.

## Возможности
- Чтение множества CSV-файлов
- Фильтрация файлов по маске (level, trade и т.д.)
- Сортировка всех данных по receive_ts
- Инкрементальный расчёт медианы через Boost.Accumulators
- Надёжная обработка ошибок
- Логирование через spdlog
- Конфигурация через TOML

## Зависимости
Boost.Program_options  
Boost.Accumulators  
toml++  
spdlog  

Все зависимости подключаются через CMake FetchContent.

## Требования
- Компилятор с поддержкой C++23 (GCC 13+, Clang 16+, MSVC 2022+)
- CMake версии не ниже 3.23

## Структура проекта
csv_median_calculator/
- CMakeLists.txt  
- README.md  
- config.toml  
- src/  
- examples/

## Конфигурация
Файл config.toml:
[main]
input = "./examples/input"
output = "./examples/output"
filename_mask = ["level", "trade"]

input — обязательный путь к входным CSV.  
output — необязательный путь для выходных файлов.  
filename_mask — список строк для фильтрации имён файлов.

## Сборка
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release  
cmake --build build  

## Запуск
./build/csv_median_calculator -config config.toml  
или  
./build/csv_median_calculator  

## Формат входных файлов
level.csv:
receive_ts;exchange_ts;price;quantity;side;rebuild  

trade.csv:
receive_ts;exchange_ts;price;quantity;side  

## Формат выходного файла
receive_ts;price_median  

Запись производится только если медиана изменилась.

## Алгоритм
1. Чтение аргументов командной строки
2. Загрузка и валидация config.toml
3. Поиск CSV-файлов
4. Фильтрация по filename_mask
5. Чтение данных
6. Сортировка по receive_ts
7. Инкрементальный расчёт медианы
8. Запись изменений в выходной CSV

## Логирование
Все важные события и ошибки логируются через spdlog с форматированием std::format.
