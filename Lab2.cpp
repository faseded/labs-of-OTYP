#include <iostream>
#include <fstream>
using namespace std;
const short st_num = 5;//количество состояний и сигналов
const short sig_num = 3;


enum signals { Letter, Digit, Other }; // перечисление сигналов
enum states { Start, Word, Number, Final, Notneed }; // состояния автомата

void create_tab(states(*table)[st_num]) {//матрица переходов состояний

    table[Digit][Start] = Number;
    table[Digit][Number] = Number;
    table[Digit][Notneed] = Notneed;
    table[Digit][Word] = Final;
    table[Digit][Final] = Final;

    table[Letter][Start] = Word;
    table[Letter][Number] = Final;
    table[Letter][Word] = Word;
    table[Letter][Final] = Final;
    table[Letter][Notneed] = Notneed;

    table[Other][Start] = Notneed;
    table[Other][Number] = Notneed;
    table[Other][Word] = Notneed;
    table[Other][Final] = Notneed;
    table[Other][Notneed] = Notneed;

}

signals check(char c) {//функция определяющая сигнал
    if (c >= '0' && c <= '9')  return (Digit);
    if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) return (Letter);
    return(Other);
}

char* analys(char* f, int size, states(*tab)[st_num]) {//функция анализирующая символы
    int size_word = 0;
    char* s = new char[size + 1];//выделяем память под выбранные слова
    char* start = s;
    while (*f != '\0') {
        char* beg = f;
        states st = states::Start;
        bool flag = false;
        while (*f != ' ' && *f != '\0' && *f != '\t' && *f != '\n') {//находим состояние для строки до разделителя
            st = tab[check(*f++)][st];
        }
        size_word = f - beg; //находим количество символов
        if (size_word <= 6)flag = true;//проверяем длинну
        if (st == states::Final && flag) {//проевряем состояние
            while (beg != f) {//записываем в другую строку
                *s++ = *beg++;
            }
            *s++ = ' ';
        }
        f++;
    }
    *--s = '\0';
    return start;//возвращаем отобранные слова
}

void readfile(ifstream& inf, ofstream& outf) {

    inf.seekg(0, inf.end);//определяем размер входного массива
    int size = inf.tellg();
    inf.seekg(0, inf.beg);

    char* text_in = new char[size + 1];//выделяем память под исходный массив

    for (int i = 0; i < size; ++i) {//считываем данные из файла
        text_in[i] = inf.get();
    }
    text_in[size] = '\0';

    states curr_tab[sig_num][st_num];
    create_tab(curr_tab);//создаем матрицу состояний 

    char* text = analys(text_in, size, curr_tab);//функция анализа
    outf << text;//записываем выбранные слова в файл

    delete[] text_in; // Освобождаем память
    delete[] text;
}

int main() {
    ifstream inf("input.txt", std::ios::binary);//открываем файлы
    ofstream outf("output.txt");

    if (!inf.is_open()) {
        cout << "Incorrect open file to read" << endl;
        return 1;
    }
    if (!outf.is_open()) {
        cout << "Incorrect open file to write" << endl;
        return 1;
    }

    readfile(inf, outf);//главная функция

    inf.close();//закрываем файлы
    outf.close();
    return 0;
}