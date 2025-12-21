**Первая часть тестового задания:** 
1. Сборочные файлы генерируются с помощью cmake, собирается через make (компилировалось на Ubuntu 22.04 gcc 11.0.4) 
2. Тестовое окружение - googletest (C++) без использования функционала C++, только тестовое окружение. 
3. Для сборки: 

- 3.1 Без тестов и отладочного вывода
```bash
mkdir build && cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
make
```
- 3.2 С тестами и отладочным выводом
```bash
mkdir build && cd build
cmake -DCMAKE_BUILD_TYPE=Debug -DENABLE_TESTS=OFF ..
make

ctest -V
```