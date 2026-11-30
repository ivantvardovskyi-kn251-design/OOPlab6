#include <fstream>
#include <iostream>
#include <string>
#include <windows.h>

#include "number.hpp"

std::ofstream out;

void Print(const std::string& s) {
    std::cout << s << "\n";
    out << s << "\n";
}

void Calc(const Number& a, const Number& b) {
    Number* sum = a + b;
    Number* diff = a - b;
    Print(a.TypeName() + " " + a.ToString() + "  і  " + b.TypeName() + " " + b.ToString());
    Print("   a + b = " + sum->ToString() + "   (результат: " + sum->TypeName() + ")");
    Print("   a - b = " + diff->ToString() + "   (результат: " + diff->TypeName() + ")");
    delete sum;
    delete diff;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    out.open("output.txt");
    std::ifstream in("input.txt");

    const int N = 4;
    Number* nums[N];
    int count = 0;
    char type;
    std::string value;
    while (count < N && in >> type >> value) {
        if (type == 'I') nums[count++] = new IntegerNumber(value);
        else nums[count++] = new RealNumber(value);
    }

    Print("=== Об'єкти створені динамічно через покажчик Number* ===");
    for (int i = 0; i < count; i++) Print("nums[" + std::to_string(i) + "] -> " + nums[i]->TypeName() + " " + nums[i]->ToString());

    Print("\n=== Виклик поліморфних операторів ===");
    for (int i = 0; i < count; i++)
        for (int j = i + 1; j < count; j++) Calc(*nums[i], *nums[j]);

    for (int i = 0; i < count; i++) delete nums[i];
    Print("\nУсі об'єкти знищено через покажчик на базовий клас (віртуальний деструктор).");
    Print("Результати записано у файл output.txt");
    return 0;
}
