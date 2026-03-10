#include <iostream>
#include <fstream>
#include <vector>
#include <cstring>
using namespace std;

const int st_lex = 12;//размер матриц
const int typ_lex = 9;
const int st_syn = 13;
const int typ_syn = 9;

enum states { S, ID, VL, WL, CO, COB, COO, AO, EQ, KW, SC, F };  // состояния лексического анализатора
enum signals { letter, digit, more, les, eqqually, sign, separator, sc, other }; // типы данных для лексического анализатора
enum SStates { ao, co, do1, un, lp, eq, id, vl, wl };      // типы лексем для обозначения слова
enum syn_states { SS, DO, UNTIL, COND, COND2, COND3, OPER, OPER2, OPER3, OPER4, OPER5, LOOP, WL1 };  // состояния автомата для синтаксического анализатора

const char* arr[9] = { "ao", "co", "do", "un", "lp", "eq", "id", "vl", "wl" };//ключевые слова

struct Lex {//структура
    SStates type;
    char* str;
};

void create_tab(states(*tab)[st_lex]) {//таблица переходов лексического анализатора
    tab[letter][S] = ID;
    tab[letter][ID] = ID;
    tab[letter][VL] = WL;
    tab[letter][WL] = WL;
    tab[letter][CO] = F;
    tab[letter][COO] = F;
    tab[letter][AO] = F;
    tab[letter][EQ] = F;
    tab[letter][SC] = F;
    tab[letter][COB] = F;

    tab[digit][S] = VL;
    tab[digit][ID] = ID;
    tab[digit][VL] = VL;
    tab[digit][WL] = WL;
    tab[digit][CO] = F;
    tab[digit][COO] = F;
    tab[digit][AO] = F;
    tab[digit][EQ] = F;
    tab[digit][SC] = F;
    tab[digit][COB] = F;

    tab[more][S] = COB;
    tab[more][ID] = F;
    tab[more][VL] = F;
    tab[more][WL] = F;
    tab[more][CO] = COO;
    tab[more][COO] = F;
    tab[more][AO] = F;
    tab[more][EQ] = F;
    tab[more][SC] = F;
    tab[more][COB] = F;

    tab[les][S] = CO;
    tab[les][ID] = F;
    tab[les][VL] = F;
    tab[les][WL] = F;
    tab[les][CO] = F;
    tab[les][COO] = F;
    tab[les][AO] = F;
    tab[les][EQ] = F;
    tab[les][SC] = F;
    tab[les][COB] = F;

    tab[eqqually][S] = EQ;
    tab[eqqually][ID] = F;
    tab[eqqually][VL] = F;
    tab[eqqually][WL] = WL;
    tab[eqqually][CO] = COO;
    tab[eqqually][COO] = F;
    tab[eqqually][AO] = F;
    tab[eqqually][EQ] = F;
    tab[eqqually][SC] = F;
    tab[eqqually][COB] = COO;

    tab[sign][S] = AO;
    tab[sign][ID] = F;
    tab[sign][VL] = F;
    tab[sign][WL] = F;
    tab[sign][CO] = F;
    tab[sign][COO] = F;
    tab[sign][AO] = F;
    tab[sign][EQ] = F;
    tab[sign][SC] = F;
    tab[sign][COB] = F;

    tab[separator][S] = S;
    tab[separator][ID] = F;
    tab[separator][VL] = F;
    tab[separator][WL] = F;
    tab[separator][CO] = F;
    tab[separator][COO] = F;
    tab[separator][AO] = F;
    tab[separator][EQ] = F;
    tab[separator][SC] = F;
    tab[separator][COB] = F;

    tab[other][S] = WL;
    tab[other][ID] = WL;
    tab[other][VL] = F;
    tab[other][WL] = WL;
    tab[other][CO] = F;
    tab[other][COO] = F;
    tab[other][AO] = F;
    tab[other][EQ] = F;
    tab[other][SC] = F;
    tab[other][COB] = F;

    tab[sc][S] = SC;
    tab[sc][ID] = F;
    tab[sc][VL] = F;
    tab[sc][WL] = F;
    tab[sc][CO] = F;
    tab[sc][COO] = F;
    tab[sc][AO] = F;
    tab[sc][EQ] = F;
    tab[sc][SC] = F;
    tab[sc][COB] = F;
}

syn_states table[typ_syn][st_syn] = {//таблица синтаксического анализа
    //          SS    DO     UNTIL  COND    COND2   COND3  OPER   OPER2  OPER3  OPER4  OPER5  LOOP  WL1
    /*0 ao*/   {WL1,  WL1,   WL1,   WL1,    WL1,    WL1,   WL1,   WL1,   OPER4, WL1,   OPER4, WL1,  WL1},
    /*1 co*/   {WL1,  WL1,   WL1,   COND2,  WL1,    WL1,   WL1,   WL1,   WL1,   WL1,   WL1,   WL1,  WL1},
    /*2 do*/   {DO,   WL1,   WL1,   WL1,    WL1,    WL1,   WL1,   WL1,   WL1,   WL1,   WL1,   WL1,  WL1},
    /*3 un*/   {WL1,  UNTIL, WL1,   WL1,    WL1,    WL1,   WL1,   WL1,   WL1,   WL1,   WL1,   WL1,  WL1},
    /*4 lp*/   {WL1,  WL1,   WL1,   WL1,    WL1,    WL1,   WL1,   WL1,   LOOP,  WL1,   LOOP,  WL1,  WL1},
    /*5 eq*/   {WL1,  WL1,   WL1,   WL1,    WL1,    WL1,   OPER2, WL1,   WL1,   WL1,   WL1,   WL1,  WL1},
    /*6 id*/   {WL1,  WL1,   COND,  OPER,   COND3,  OPER,  WL1,   OPER3, WL1,   OPER5, WL1,   WL1,  WL1},
    /*7 vl*/   {WL1,  WL1,   COND,  OPER,   COND3,  OPER,  WL1,   OPER3, WL1,   OPER5, WL1,   WL1,  WL1},
    /*8 wl*/   {WL1,  WL1,   WL1,   WL1,    WL1,    WL1,   WL1,   WL1,   WL1,   WL1,   WL1,   WL1,  WL1}
};

signals get(char c) {//функция проверки сигнала
    if (c >= '0' && c <= '9')return digit;
    if (c == '+' || c == '-')return sign;
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))return letter;
    if (c == '>')return more;
    if (c == '=')return eqqually;
    if (c == '<')return les;
    if (c == ' ' || c == '\n' || c == '\t' || c == '\0')return separator;
    if (c == ';') return sc;
    return other;
}

SStates check(Lex*& lex, int length, states pst) {//функция определяющая лексему
    if (pst == ID) {
        if (!strcmp(lex->str, "do")) return do1;
        else if (!strcmp(lex->str, "until")) return un;
        else if (!strcmp(lex->str, "loop")) return lp;
        else if (length > 5) return wl;
        else return id;
    }
    else if (pst == VL) {
        int num = atoi(lex->str);
        if (num >= -32768 && num <= 32768) return vl;
        else return wl;
    }
    else if (pst == EQ) return eq;
    else if (pst == COO || pst == COB || pst == CO) return co;
    else if (pst == AO) return ao;
    else return wl;
}

void lex_analis(states(*tab)[st_lex], char* str, vector<Lex*>& res, int size) {//функция лексического анализа
    states st = S;//начальное сосояние
    states pst = st;
    int cur = 0;//позиция в строке лексемы
    Lex* lex = new Lex;//новая лексема
    lex->str = new char[size];

    for (int i = 0; i < size; ++i) {//проходим по строке
        pst = st;
        st = tab[get(str[i])][st];//определяем состояние
        if (st == F) {//если нашли слово
            lex->str[cur] = '\0';//добавлем терминирующий ноль
            lex->type = check(lex, cur, pst);//проверяем тип лексемы
            cout << lex->type;
            res.push_back(lex);//обавляем в вектор
            lex = new Lex;//обновляем лексему 
            lex->str = new char[size - i];
            cur = 0;
            st = tab[get(str[i])][S];//пропускаем разделитель
        }
        if (st != S) {//двигаемся дальше по строке
            lex->str[cur++] = str[i];
        }
    }
    if (cur > 0) {//еслинет завершающего разделителя 
        lex->str[cur] = '\0';
        lex->type = check(lex, cur, pst);
        res.push_back(lex);
    }
    else {
        delete[] lex->str;
        delete lex;
    }
}

bool syn_analis(vector<Lex*>& lexs, unsigned int& pos, vector<const char*>& cor) {//функция синтаксического анализа
    syn_states prev = SS, curr = SS;
    while (pos < lexs.size() && curr != WL1) {//определяем смысл лексем
        prev = curr;
        curr = table[lexs[pos]->type][curr];
        ++pos;
    }

    if (pos == lexs.size() && curr != WL1) {//если ошибка в последней
        prev = curr;
    }

    if (curr != LOOP) {//записываем возможные варианты
        for (int i = 0; i < typ_syn; ++i) {
            if (table[i][prev] != WL1) {
                cor.push_back(arr[i]);
            }
        }
    }
    return curr == LOOP;
}


int main() {
    ifstream inf("input.txt");
    ofstream outf("output.txt");

    inf.seekg(0, ios::end);//определяем размер файла
    int size = inf.tellg();
    inf.seekg(0, ios::beg);

    char* str = new char[size + 1];
    inf.getline(str, size + 1, '\0');//считываем

    states tab[typ_lex][st_lex];//создаем таблицу
    create_tab(tab);
    vector<Lex*> lexs;//вектор лексем
    lex_analis(tab, str, lexs, size + 1);//лексический анализ

    vector<const char*> cor;//вектор предложенных вариантов
    unsigned int pos = 0;
    bool f = syn_analis(lexs, pos, cor);//синтаксический анализ

    if (lexs.size()) {//вывод результатов анализа
        for (unsigned int i = 0; i < lexs.size(); ++i) {
            outf << lexs[i]->str << '[' << arr[lexs[i]->type] << "] ";
        }
        outf << '\n';
        if (f) {
            outf << "OK";
        }
        else {
            outf << pos - 1 << ' ';
            for (const char* elem : cor) {
                outf << elem << ' ';
            }
        }
    }
    for (Lex* elem : lexs) {//освобождение памяти
        delete[] elem->str;
        delete elem;
    }
    lexs.clear();
    delete[] str;

    inf.close();
    outf.close();
    return 0;
}