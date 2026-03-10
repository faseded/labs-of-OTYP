#include <iostream>
#include <fstream>

using namespace std;
const short max_len = 256;

void serch(char* t_fir, ofstream& outf, bool& first_word) {
    char* start = t_fir;
    while (*t_fir != '\0') {
        // Пропускаем разделители (пробел, таб и т.д.)
        while (*t_fir != '\0' && (*t_fir == ' ' || *t_fir == '\t')) {
            t_fir++;
        }

        start = t_fir;
        bool has_num = false;
        bool has_sym = false;

        // Идем по слову
        while (*t_fir != '\0' && *t_fir != ' ' && *t_fir != '\t') {
            if (*t_fir >= '0' && *t_fir <= '9') has_num = true;
            if ((*t_fir >= 'A' && *t_fir <= 'Z') || (*t_fir >= 'a' && *t_fir <= 'z')) has_sym = true;
            t_fir++;
        }

        // Если слово подходит и оно не пустое
        if (has_num && has_sym && start != t_fir) {
            if (!first_word) {
                outf << " ";
                cout << " ";
            }
            while (start != t_fir) {
                outf << *start;
                cout << *start;
                start++;
            }
            first_word = false;
        }
    }
}

void compile(ifstream& inf, ofstream& outf) {
    char text_in[max_len];
    bool first_word = true; // Чтобы не ставить лишний пробел в самом начале
    while (inf.getline(text_in, max_len)) {
        serch(text_in, outf, first_word);
    }
}

int main() {
    ifstream inf("input.txt");
    ofstream outf("output.txt");

    if (inf.is_open() && outf.is_open()) {
        compile(inf, outf);
    }

    inf.close();
    outf.close();
    return 0;
}
