#include <iostream>
#include <fstream>
#include <iomanip>
#include <windows.h>

#define NOMINMAX // Для Windows API

using namespace std;

const int MatrixSize = 100;

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int matrix[MatrixSize][MatrixSize];
    string sourceFileName = "matrix_source.txt";
    string destFileName;

    // Генерація файлу
    cout << "Генерація файлу '" << sourceFileName << "' з матрицею 100х100..." << endl;
    ofstream genFile(sourceFileName);
    if (!genFile) {
        cerr << "Помилка створення файлу!" << endl;
        return 1;
    }
    // Заповнення випадковими числами 10-99
    for (int i = 0; i < MatrixSize; i++) {
        for (int j = 0; j < MatrixSize; j++) {
            genFile << (10 + (i + j) % 90) << " ";
        }
        genFile << endl;
    }
    genFile.close();
    cout << "Файл успішно створено.\n" << endl;

    // Зчитування матриці з файлу 
    ifstream sourceFile(sourceFileName);
    if (!sourceFile) {
        cerr << "Не вдалося відкрити файл для читання!" << endl;
        return 1;
    }

    for (int i = 0; i < MatrixSize; i++) {
        for (int j = 0; j < MatrixSize; j++) {
            sourceFile >> matrix[i][j];
        }
    }
    sourceFile.close();

    // Введення параметрів підматриці
    int startRow, startCol, subHeight, subWidth;

    cout << "Введіть ім'я файлу для результату (напр. result.txt): ";
    cin >> destFileName;

    cout << "Введіть початковий рядок (0-99): ";
    cin >> startRow;
    cout << "Введіть початковий стовпець (0-99): ";
    cin >> startCol;
    cout << "Введіть висоту підматриці: ";
    cin >> subHeight;
    cout << "Введіть ширину підматриці: ";
    cin >> subWidth;

    // Перевірка та запис 
    // Перевірка, чи не виходять координати за межі
    if (startRow < 0 || startCol < 0 ||
        startRow + subHeight > MatrixSize ||
        startCol + subWidth > MatrixSize) {
        cerr << "\nПомилка: Підматриця виходить за межі основної матриці!" << endl;
        system("pause");
        return 1;
    }

    ofstream destFile(destFileName);
    if (!destFile) {
        cerr << "Помилка створення файлу результату!" << endl;
        return 1;
    }

    cout << "\n--- Запис підматриці у файл ---" << endl;
    for (int i = startRow; i < startRow + subHeight; i++) {
        for (int j = startCol; j < startCol + subWidth; j++) {
            // Запис у файл
            destFile << setw(3) << matrix[i][j] << " ";
            // вивід на екран для перевірки
            cout << setw(3) << matrix[i][j] << " ";
        }
        destFile << endl;
        cout << endl;
    }
    destFile.close();

    cout << "\nУспішно записано у файл '" << destFileName << "'." << endl;

    system("pause");
    return 0;
}