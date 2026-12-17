# sec4_replace

Консольная программа на C++17 заменяет адреса Git-репозиториев в вызовах
`FetchContent_Declare` по таблице соответствий. С её помощью можно переключить
зависимости проекта на зеркала, сохранив версии `GIT_TAG`, кавычки и отступы.

## Быстрый запуск

Выполняйте команды из корня проекта. Для сборки самой программы достаточно
компилятора с поддержкой C++17. Пример для PowerShell с GCC на Windows

```powershell
g++ -std=c++17 programma/main.cpp programma/read.cpp programma/replacer.cpp -o sec4_replace.exe
.\sec4_replace.exe
Get-Content examples/result.cmake
```

Пути заданы в `programma/main.cpp`. При успешном запуске программа молча
перезаписывает `examples/result.cmake`. Исходный файл `examples/CMakeLists.txt`
остаётся без изменений. Корневой `CMakeLists.txt` служит для сборки утилиты.

## Правила замены

В `examples/rules.txt` укажите по одной паре адресов на строку. Разделяйте
адреса обычным пробелом, без кавычек и табуляции.

```text
https://github.com/google/googletest.git https://mirror.example.com/googletest.git
https://github.com/catchorg/Catch2.git https://mirror.example.com/Catch2.git
```

Адреса на `mirror.example.com` приведены для демонстрации. Для реальной сборки
укажите доступные зеркала. Сама утилита не подключается к репозиториям.

Например, из первой зависимости в исходном файле получится

```cmake
FetchContent_Declare(
    googletest
    GIT_REPOSITORY "https://mirror.example.com/googletest.git"
    GIT_TAG v1.14.0
)
```

Для каждого найденного адреса нужно точное совпадение с ключом правила.
Если ключ повторяется, действует последнее значение. При пропущенном правиле
программа выводит ошибку и возвращает код 1. В этом случае предыдущий
`result.cmake` может остаться на диске.

## Сборка с тестами

Понадобятся CMake 3.16 или новее, Git, компилятор C++17 и доступ к GitHub
для первоначальной загрузки GoogleTest v1.17.0. Для MinGW на Windows выполните

```powershell
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
.\build\sec4_replace_tests.exe
.\build\sec4_replace.exe
```

Для Linux с GCC и Make

```sh
cmake -S . -B build
cmake --build build
./build/sec4_replace_tests
./build/sec4_replace
```

В `tests/test_read.cpp` проверяются чтение файлов и разбор правил,
в `tests/test_replacer.cpp` — замена ссылок. Всего 18 тестов.

## Ограничения

Модуль `programma/read.cpp` загружает файлы целиком. Модуль
`programma/replacer.cpp` ищет текст `FetchContent_Declare` с учётом регистра
и обрабатывает первый `GIT_REPOSITORY` до ближайшей закрывающей скобки.
Поддерживаются адреса в двойных кавычках и без них. Комментарии, вложенные
скобки и переменные CMake требуют ручной проверки результата.
