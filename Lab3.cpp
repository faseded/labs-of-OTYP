#include <iostream>
#include <fstream>
#include <vector>
#include <cstring>
using namespace std;
const int sig_num = 8;//размер матрицы состояний
const int st_num = 11;

enum signals { Letter, Digit, Less, More, Equally, Sign, Separator, Other }; // перечисление сигналов
enum states { S, ID, VL, WL, CO, COO, AO, EQ, SC, KW, F };  //состояния

void cr_tab(states(*table)[st_num]) {//матрица переходов состояний

    table[Digit][S] = VL;
    table[Digit][ID] = ID;
    table[Digit][VL] = VL;
    table[Digit][WL] = WL;
    table[Digit][CO] = F;
    table[Digit][COO] = F;
    table[Digit][AO] = F;
    table[Digit][EQ] = F;
    table[Digit][SC] = F;

    table[Letter][S] = ID;
    table[Letter][ID] = ID;
    table[Letter][VL] = WL;
    table[Letter][WL] = WL;
    table[Letter][CO] = F;
    table[Letter][COO] = F;
    table[Letter][AO] = F;
    table[Letter][EQ] = F;
    table[Letter][SC] = F;

    table[Less][S] = COO;
    table[Less][ID] = F;
    table[Less][VL] = F;
    table[Less][WL] = F;
    table[Less][CO] = F;
    table[Less][COO] = F;
    table[Less][AO] = F;
    table[Less][EQ] = F;
    table[Less][SC] = F;

    table[More][S] = COO;
    table[More][ID] = F;
    table[More][VL] = F;
    table[More][WL] = F;
    table[More][CO] = F;
    table[More][COO] = CO;
    table[More][AO] = F;
    table[More][EQ] = F;
    table[More][SC] = F;

    table[Other][S] = WL;
    table[Other][ID] = WL;
    table[Other][VL] = WL;
    table[Other][WL] = WL;
    table[Other][CO] = F;
    table[Other][COO] = F;
    table[Other][AO] = F;
    table[Other][EQ] = F;
    table[Other][SC] = F;

    table[Equally][S] = EQ;
    table[Equally][ID] = F;
    table[Equally][VL] = F;
    table[Equally][WL] = F;
    table[Equally][CO] = F;
    table[Equally][COO] = CO;
    table[Equally][AO] = F;
    table[Equally][EQ] = F;
    table[Equally][SC] = F;

    table[Sign][S] = AO;
    table[Sign][ID] = F;
    table[Sign][VL] = F;
    table[Sign][WL] = F;
    table[Sign][CO] = F;
    table[Sign][COO] = F;
    table[Sign][AO] = F;
    table[Sign][EQ] = F;
    table[Sign][SC] = F;

    table[Separator][S] = S;
    table[Separator][ID] = F;
    table[Separator][VL] = F;
    table[Separator][WL] = F;
    table[Separator][CO] = F;
    table[Separator][COO] = F;
    table[Separator][AO] = F;
    table[Separator][EQ] = F;
    table[Separator][SC] = F;
}

struct Lex {//структура
    states type;
    char* str;
};

signals get(char c) {//функция проверки сигнала
    if (c >= '0' && c <= '9')return Digit;

    if (c == '+' || c == '-')return Sign;

    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))return Letter;

    if (c == '>')return More;

    if (c == '=')return Equally;

    if (c == '<')return Less;

    if (c == ' ' || c == '\n' || c == '\t' || c == '\0')return Separator;

    return Other;
}

states check(Lex*& lex, int length) {//функция проверяющая тип лексемы
    if (lex->type == COO)return CO;//обрабатываем составные символы

    if (lex->type == ID) {
        if (!strcmp(lex->str, "do") || !strcmp(lex->str, "until") || !strcmp(lex->str, "loop"))//если относится к ключевым словам
            return KW;
        if (length <= 5)//если идентифиуатор не превышает нужную длинну
            return ID;
        return WL;
    }

    if (lex->type == VL) {//проверяем границы числового диапазона
        if (atoi(lex->str) >= -32768 && atoi(lex->str) <= 32767) return VL;
        return WL;
    }
    return lex->type;
}

void analys(vector<Lex*>& vec, char* str, int size, states(*tab)[st_num]) {//основная функция анализа
    states st = S;//начальное сосояние
    int cur = 0;//позиция в строке лексемы
    Lex* lex = new Lex;//новая лексема
    lex->str = new char[size];

    for (int i = 0; i < size; ++i) {//проходим по строке
        st = tab[get(str[i])][st];//определяем состояние
        if (st == F) {//если нашли слово
            lex->str[cur] = 0;//добавлем терминирующий ноль
            lex->type = check(lex, cur);//проверяем тип лексемы
            vec.push_back(lex);//обавляем в вектор
            lex = new Lex;//обновляем лексему 
            lex->str = new char[size - i];
            cur = 0;
            st = S;
            st = tab[get(str[i])][st];//пропускаем разделитель
        }
        if (st != S) {//двигаемся дальше по строке
            lex->str[cur++] = str[i];
            lex->type = st;
        }
    }
    delete[] lex->str;
    delete lex;
}

void write(vector<Lex*>& vec, ofstream& outf) {//записываем в файл
    int size = vec.size();
    for (int i = 0; i < size; ++i) {//записываем все лексемы
        outf << vec[i]->str;
        switch (vec[i]->type) {
        case WL: {
            outf << "[wl] ";
            break;
        }
        case ID: {
            outf << "[id] ";
            break;
        }
        case VL: {
            outf << "[vl] ";
            break;
        }
        case CO: {
            outf << "[co] ";
            break;
        }
        case AO: {
            outf << "[ao] ";
            break;
        }
        case EQ: {
            outf << "[eq] ";
            break;
        }
        case KW: {
            outf << "[kw] ";
            break;
        }
        default: {
            break;
        }
        }
    }
    outf << '\n';

    for (int i = 0; i < size; ++i) {//записываем идентификаторы
        if (vec[i]->type == ID)
            outf << vec[i]->str << ' ';
    }
    outf << '\n';

    for (int i = 0; i < size; ++i) {//записываем числа
        if (vec[i]->type == VL)
            outf << vec[i]->str << ' ';
    }
}

void del(vector<Lex*>& vec) {//освобождаем память
    for (int i = 0; i < int(vec.size()); ++i) {
        delete[] vec[i]->str;
        delete vec[i];
    }
    vec.clear();
}

int main() {
    ifstream inf("input.txt");//открываем файлы
    ofstream outf("output.txt");

    inf.seekg(0, ios::end);//определяем размер файла
    int size = inf.tellg();
    inf.seekg(0, ios::beg);

    char* line = new char[size + 1];
    inf.getline(line, size + 1, '\0');//считываем символы

    states curr_tab[sig_num][st_num];
    cr_tab(curr_tab);//создаем матрицу состояний

    vector<Lex*> vec;//вектор хранящий лексемы
    analys(vec, line, size + 1, curr_tab);//функия анализа

    write(vec, outf);//записываем файл
    delete[] line;//освобождаем память и закрываем файлы
    del(vec);
    inf.close();
    outf.close();
    return 0;
}