# vclient — сетевой клиент (курсовая, ТиМП, ПГУ)
Китаев Сергей 25ПИ1
## Сборка
```bash
    sudo apt install -y g++ cmake libboost-program-options-dev libcrypto++-dev libunittest++-dev
    cmake -B build && cmake --build build
```
## Запуск
```bash
    ./build/vclient -a 127.0.0.1 -i input.txt -o result.bin -c ~/.config/vclient.conf
```
## Параметры
    -a, --address  адрес сервера (обязательный)
    -p, --port     порт (по умолчанию 33333)
    -i, --input    файл исходных данных (обязательный)
    -o, --output   файл результатов (обязательный)
    -c, --config   файл ЛОГИН:user ПАРОЛЬ:P@ssW0rd (по умолчанию ~/.config/vclient.conf)
    -h, --help     справка
## Модульное тестирование
```bash
./build/vclient_tests
```
## Проверка CLI

```bash
# Вывод справки
./build/vclient -h

# Справка (запуск без параметров)
./build/vclient

# Ошибка: отсутствует входной файл
./build/vclient -a 127.0.0.1 -i missing.txt -o r.bin
# → Error: DataReader::open(missing.txt): basic_ios::clear: iostream error

# Ошибка: сервер недоступен
./build/vclient -a 127.0.0.1 -i input.txt -o r.bin
# → Error: connect: Connection refused
```
## Функциональное и приёмочное тестирование
### 1. Подготовка данных
```bash
cat > input.txt << 'EOF'
2
3 1.5 2.5 3.5
2 -10.0 10.0
EOF
mkdir -p ~/.config && echo "user:P@ssW0rd" > ~/.config/vclient.conf
```
### 2. Запуск сервера и выдача прав на его запуск
```bash
chmod +x server_static
./server_static -T double -H SHA224 -S client &
```
### 3. Полный цикл клиента
```bash
./build/vclient -a 127.0.0.1 -i input.txt -o result.bin -c ~/.config/vclient.conf
```
### 4. Проверка результата (должно быть 20 байт)
```bash
ls -l result.bin && xxd result.bin
```
## Генерация документации Doxygen
### Установка зависимостей
```bash
sudo apt install -y doxygen texlive-latex-base texlive-latex-recommended texlive-latex-extra texlive-lang-cyrillic
```
### Генерация HTML и LaTeX
```bash
doxygen Doxyfile
```
### Сборка PDF
```bash
cd build/doxygen/latex
pdflatex -interaction=nonstopmode refman.tex
pdflatex -interaction=nonstopmode refman.tex
pdflatex -interaction=nonstopmode refman.tex
```
