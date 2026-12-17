Заготовка проекта к практической работе «Основы языка ассемблера x86-64».

1. Установите NASM (https://www.nasm.us, версия 2.15 или новее) и добавьте
   каталог с nasm.exe в переменную PATH. Проверка: nasm -v
2. Откройте этот каталог в CLion: File -> Open.
3. В CMakeLists.txt укажите номер своего варианта: set(VARIANT N ...),
   затем File -> Reload CMake Project.
4. Конфигурации запуска t1_disasm ... t5_stack появятся автоматически.

Структура:
  common/abi.inc     - имена регистров-аргументов для Windows и Linux
  common/check.hpp   - макрос CHECK_EQ для тестов
  tN_*/main.cpp      - тесты на C++ (не изменяйте)
  tN_*/*.asm         - ваши решения
