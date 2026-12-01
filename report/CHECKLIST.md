# Соответствие обязательным результатам

1. **Выполнено: Makefile ЛР1 и перенаправление stdout.** lab01/Makefile; lab01/laba1_all.txt; lab01/all.txt; lab01/errors.txt
2. **Выполнено: Размеры, диапазоны, 304, степени двойки.** types.c; evidence/types.txt
3. **Выполнено: Неинициализированные массивы и исправление.** experiments/arrays_uninitialized.c; arrays.c; evidence/arrays_uninitialized-O0.txt; evidence/arrays_uninitialized-O2.txt
4. **Выполнено: ASCII в четырёх типах и sizeof.** ascii_arrays.c; experiments/wrong_string.c; evidence/ascii_arrays.txt
5. **Выполнено: printf, scanf, управляющие последовательности.** io_demo.c; evidence/io-valid.txt; evidence/io-invalid-int.txt
6. **Выполнено: Токены a+++b, b---a и UB.** operators.c; experiments/unsequenced.c; evidence/operators.txt
7. **Выполнено: Битовый регистр и двоичный вывод.** device.c; device.h; evidence/workload-O0-1.txt
8. **Выполнено: enum, switch, три цикла, progress bar.** main.c; evidence/progress-live.txt; evidence/progress-frames.txt
9. **Выполнено: 8–15 секунд, без sleep, минимум 100000 значений.** workload_config.h; evidence/timings.json; evidence/calibration.json
10. **Выполнено: Три таймера одного участка.** timer.c; timer.h; evidence/timings.json; evidence/clock-probe.txt
11. **Выполнено: Сравнение -O0 и -O2.** Makefile; evidence/timings.json
12. **Выполнено: Многофайловость, global, static, extern.** main.c; device.c; device.h; timer.c; timer.h; evidence/internal-access-build.txt
13. **Выполнено: auto в C17/C23.** experiments/auto_probe.c; evidence/auto_probe-c17-build.txt; evidence/auto_probe-c23.txt
14. **Выполнено: const, define, макросы, DEBUG.** macros.c; evidence/macros.txt; evidence/macros-debug.txt; experiments/macro_side_effect.c
15. **Выполнено: Пять стандартов, четыре различающихся возможности.** standard_probe.c; experiments/*_probe.c; evidence/standards.json
16. **Выполнено: Ручные .i, .s, .o и линковка.** evidence/manual-*.txt; evidence/main-i-excerpt.txt; evidence/main-s-excerpt.txt
17. **Выполнено: Makefile C-проекта и автоматические переменные.** Makefile; evidence/make-all-final.txt; evidence/make-incremental.txt
18. **Выполнено: CMake и out-of-source build.** CMakeLists.txt; evidence/cmake-configure-debug.txt; evidence/cmake-build-release.txt
19. **Выполнено: foreach: C и C++.** foreach.c; foreach.cpp; evidence/foreach_c.txt; evidence/foreach_cpp.txt

Примечание: журнал 13 языков — фактический сеанс студента, сохранённый из первой части работы. C-эксперименты, Make и CMake проверены нативными запусками; служебная среда ограничивает запуск Bash.
