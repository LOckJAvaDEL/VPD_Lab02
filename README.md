# Лабораторная работа № 2: язык C и сборка проекта

Коржов Даниил Кириллович, группа 103, номер по списку 10.

Исследование данных и управления в C, трёх способов измерения времени и сборки проекта
вручную, через GNU Make и CMake. Результаты экспериментов находятся в `evidence/`,
отчёт и соответствие обязательным пунктам задания — в `report/`.

## Окружение

Windows x64, Git Bash в терминале VS Code; GCC 16.2.0,
target `x86_64-w64-mingw32`. GNU Make 4.4.1 (`mingw32-make`), CMake 4.4.4.
GCC из `../../work/tools/gcc/mingw64/bin` подключается через настройки
`.vscode/settings.json` при создании терминала в этой папке. На другом компьютере
нужно установить инструменты и настроить пути к ним.

## Основная программа: короткие команды

Откройте эту папку в VS Code и создайте **новый Git Bash**. Каталог GCC, Make и CMake
будет добавлен в PATH настройками проекта. Здесь используется `mingw32-make`,
разрешённый заданием Windows-вариант GNU Make.

```bash
mingw32-make run
mingw32-make run-release
```

Первая команда собирает с `-O0`, вторая с `-O2`. Программа выполняет типы, массивы,
битовый регистр, затем три вычислительные стадии с прогрессом. Нагрузку задаёт
`DEFAULT_ITERATIONS` в `workload_config.h`. Нет искусственной задержки: используются
целочисленные вычисления, а результат каждой стадии выводится как checksum.
Три стадии используют одинаковый алгоритм и начальные данные, поэтому их checksum
должны совпасть. Итоговая маска — `0x3F`, двоично `00111111`, `all_required=YES`.

Короткий запуск для проверки сборки (он намеренно короче 8 секунд):

```bash
mingw32-make run ARGS="--iterations 100000"
```

## Отдельные примеры

```bash
mingw32-make demos
./.build/types.exe
./.build/arrays.exe
./.build/ascii_arrays.exe
./.build/operators.exe
./.build/macros.exe
./.build/foreach_c.exe
./.build/foreach_cpp.exe
printf '%s\n' '-10 20 3.5' | ./.build/io_demo.exe
printf '%s\n' 'wrong' | ./.build/io_demo.exe
```

Последний запуск должен завершиться кодом 1 и сообщением `Invalid integer input`.
`scanf` проверяет количество успешно прочитанных значений. Примеры рассчитаны на
числа в диапазоне соответствующего типа; `%u` сам по себе не запрещает знак минус.

### Сборка types.c вручную

Из корня этой папки в Git Bash:

```bash
mkdir -p .build
gcc -std=c17 -Wall -Wextra -Wpedantic -O0 types.c -o .build/types.exe
./.build/types.exe
```

Фактический вывод контрольного запуска: `evidence/types.txt`.
Размеры относятся к выбранной реализации C; их нельзя автоматически переносить на другие платформы.
В `uint64_t` помещаются значения от 0 до `2^64 - 1`. Само `2^64` показано текстом:
оно не вычисляется переполняющейся арифметикой и не получается сдвигом на 64 бита.

## Многофайловая сборка вручную

```bash
mkdir -p .build/manual
gcc -std=c17 -Wall -Wextra -Wpedantic -O0 -DLAB2_NO_STANDALONE -c main.c -o .build/manual/main.o
gcc -std=c17 -Wall -Wextra -Wpedantic -O0 -DLAB2_NO_STANDALONE -c device.c -o .build/manual/device.o
gcc -std=c17 -Wall -Wextra -Wpedantic -O0 -DLAB2_NO_STANDALONE -c timer.c -o .build/manual/timer.o
gcc -std=c17 -Wall -Wextra -Wpedantic -O0 -DLAB2_NO_STANDALONE -c types.c -o .build/manual/types.o
gcc -std=c17 -Wall -Wextra -Wpedantic -O0 -DLAB2_NO_STANDALONE -c arrays.c -o .build/manual/arrays.o
gcc .build/manual/main.o .build/manual/device.o .build/manual/timer.o .build/manual/types.o .build/manual/arrays.o -o .build/manual/vpd_lab2.exe
./.build/manual/vpd_lab2.exe
```

`LAB2_NO_STANDALONE` исключает отдельные `main` из types.c и arrays.c при включении
их функций в общий проект. Этапы для одного файла:

```bash
gcc -std=c17 -E main.c -o .build/main.i
gcc -std=c17 -E -P main.c -o .build/main_no_lines.i
gcc -std=c17 -S main.c -o .build/main.s
gcc -std=c17 -c main.c -o .build/main.o
```

`-E` — препроцессор, `-P` убирает его маркеры строк, `-S` создаёт assembly-текст,
`-c` создаёт объект без линковки. Заголовки при `-P` не исчезают.

## CMake: сборка вне исходников

```bash
cmake -S . -B build/debug -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Debug
cmake --build build/debug
./build/debug/vpd_lab2.exe
```

Для оптимизированной версии используйте отдельную папку:

```bash
cmake -S . -B build/release -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build/release
./build/release/vpd_lab2.exe
```

CMake читает CMakeLists.txt и генерирует систему сборки; `cmake --build` запускает
её. Компилирует GCC. CMake Release обычно выбирает `-O3` в этой toolchain; точное
сравнение `-O0`/`-O2` выполняется Makefile и сохранено в `evidence/timings.json`.

## Стандарты C и макросы

Примеры независимы от основной сборки:

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -pedantic-errors experiments/auto_probe.c -o .build/auto17.exe
gcc -std=c23 -Wall -Wextra -Wpedantic -pedantic-errors experiments/auto_probe.c -o .build/auto23.exe
./.build/auto23.exe
gcc -std=c17 -DDEBUG macros.c -o .build/macros_debug.exe
./.build/macros_debug.exe
```

Первая команда намеренно должна завершиться ошибкой: вывод типа через `auto` появился
в C23. Для каждого стандарта выполнен также `standard_probe.c`; таблица результатов —
`evidence/standards.json`. `-Wpedantic` может только предупредить о расширении GCC;
`-pedantic-errors` использован дополнительно, чтобы различать строгие ISO-режимы.

## Границы экспериментов

`experiments/arrays_uninitialized.c`, `wrong_string.c`, `unsequenced.c` и
`macro_side_effect.c` намеренно содержат ошибочные операции. Они **не включены** в
основную программу и обычную цель Make. Их наблюдаемые числа не являются
эталонами и не гарантируются языком. `keyword.c`, `void_main.c` в строгом режиме и
`internal_access.c` должны давать ошибки сборки. Журналы сохраняют и диагностику,
и фактические коды завершения.

В выбранной Windows CRT `clock()` измеряет прошедшее время, что проверено отдельно
в `experiments/clock_probe.c`. Поэтому его результат не объявляется временем CPU.
`Sleep` используется только в этой отдельной проверке таймера, никогда в нагрузке.
По ISO C clock предназначен для CPU time; реализацию Windows объясняет
[документация Microsoft](https://learn.microsoft.com/en-us/cpp/c-runtime-library/reference/clock).

## Автоматические переменные Make и очистка

В правиле объектного файла `$@` означает создаваемый объект, `$<` — первый исходник,
а в правиле линковки `$^` — все объектные зависимости. При изменении device.c Make
пересобирает его объект и выполняет линковку, сохраняя актуальные остальные объекты.

```bash
mingw32-make -n debug
mingw32-make clean
```

`-n` только показывает команды. `clean` удаляет лишь `.build` этого проекта,
исходники и сохранённые результаты в `evidence` остаются. Папки CMake `build/debug`
и `build/release` — отдельные генерируемые каталоги, их не редактируют вручную.

## Разминка с лабораторной № 1

В `lab01/` включены исходники 13 программ, Makefile и фактические результаты
успешного запуска, выполненного студентом в Git Bash внутри VS Code.
Сохранён исходный `laba1_all.txt`, включая абсолютные пути того сеанса.

```bash
cd lab01
mingw32-make run-all
mingw32-make run-all > laba1_all.txt
mingw32-make run-all >> laba1_all.txt
mingw32-make run-all 2> errors.txt
mingw32-make run-all > all.txt 2>&1
cd ..
```

`>` перезаписывает stdout, `>>` дописывает, `2>` направляет stderr, `2>&1` связывает
stderr с текущим получателем stdout. Основной рабочий Makefile первой лабы также
остаётся в `../VPD_Lab01/dev/Makefile`.
