#include <iostream>
#include <fstream>
#include <windows.h>
#include <string>
using namespace std;

void checkValidInput()
{
    if (cin.fail() || cin.peek() != '\n')
    {
        throw "Невірне введення";
    }
}

void checkValidParams(double a, double b, double h, int n)
{
    if (b <= a || h <= 0 || n < 2)
    {
        throw "Введені некоректні дані";
    }
}

double calcY(double x, int n)
{
    double y;

    if (n < 2)
    {
        throw "Невірне значення n";
    }

    if (x <= 0)
    {
        y = 1.0;

        for (int i = 0; i <= n - 1; i++)
        {
            y *= (i * i + i);
        }
    }
    else
    {
        y = 0.0;

        for (int i = 0; i <= n - 1; i++)
        {
            for (int j = 0; j <= n - 1; j++)
            {
                if (i + j == 0)
                {
                    throw "Ділення на нуль";
                }

                y += x / (i + j);
            }
        }
    }

    return y;
}

//Нова функція виводу підсумкового звіту
void printReport(ostream& out, int count, int successCount, int errorCount,
    bool hasY, double minY, double maxY)
{
    out << "\nЗвіт роботи програми:" << endl;
    out << "Всього точок: " << count << endl;
    out << "Обчислено успішно: " << successCount << endl;
    out << "Помилок: " << errorCount << endl;

    if (hasY)
    {
        out << "Мінімальне y: " << minY << endl;
        out << "Максимальне y: " << maxY << endl;
    }
    else
    {
        out << "Жодного значення y не обчислено" << endl;
    }
}

// вивід результату винесено в окрему функцію
void printResult(ostream& out, int index, double x, double y)
{
    out << index << ": x = " << x << "\t"
        << "\t y = " << y << endl;
}

// вивід помилки обчислення винесено в окрему функцію
void printError(ostream& out, int index, double x, const char* error)
{
    out << index << ": x = " << x << "\t"
        << "\tПомилка: " << error << endl;
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    int n;
    double a, b, h;
    string answer;

    try
    {
        //повторне введення даних при помилці
        bool inputSuccess = false;

        while (!inputSuccess)
        {
            try {
                cout << "Введіть a: ";
                cin >> a;
                checkValidInput();

                cout << "Введіть b (b > a): ";
                cin >> b;
                checkValidInput();

                cout << "Введіть h > 0: ";
                cin >> h;
                checkValidInput();

                cout << "Введіть n (n >= 2): ";
                cin >> n;
                checkValidInput();
                checkValidParams(a, b, h, n);

                inputSuccess = true;    // якщо дані коректні, виходимо з циклу
            }
            catch (const char* ex) {
                cin.clear();             //скидаємо стан помилки потоку cin
                cin.ignore(1000, '\n');  // очищаємо буфер від некоректних символів
                cout << "Помилка: " << ex << "\nСпробуйте ввести дані ще раз." << endl;
            }
        }

        cout << "Записати результати у файл? (yes/no): ";
        cin >> answer;
        checkValidInput();

        bool toFile = (answer == "yes" || answer == "y" ||
            answer == "Y" || answer == "YES" || answer == "Yes");

        ofstream fout;
        string fileName = "results";    // назва файлу тепер зберігається у змінній


        if (toFile)
        {
            // користувач може змінити назву файлу
            cout << "Записи будуть збережені у файл(results.txt). Змінити назву файлу? (yes/no): ";
            cin >> answer;
            if (answer == "yes" || answer == "y" || answer == "Y" || answer == "YES" || answer == "Yes") {
                cout << "Назва файлу (Приклад: my_results): ";
                cin >> fileName;
                checkValidInput();
            }
            fout.open(fileName + ".txt");    // Назва тепер береться зі змінної
            if (!fout.is_open())
            {
                throw "Помилка відкриття файлу";
            }
            fout << "Вхідні дані: a = " << a << ", b = " << b << ", h = " << h << ", n = " << n << "\nРезультати обчислень:" << endl; // Запис введених даних у файл
        }

        // Ініціалізація нових змінних для підсумкового звіту
        int count = 0;
        int successC = 0;
        int errorC = 0;
        bool hasY = false;
        double minY = 0;
        double maxY = 0;

        for (int i = 1; a + (i - 1) * h <= b; i++)
        {
            double x = a + (i - 1) * h;
            try
            {
                count++;    // Рахуємо кількість обчислених
                double y = calcY(x, n);
                printResult(cout, i, x, y);    // Вивід через функцію
                successC++;                // Рахуємо успішні обчислення

                if (toFile)
                    printResult(fout, i, x, y);    // Запис в файл через функцію

                // Пошук мінімального та максимального y для звіту
                if (hasY == false)
                {
                    minY = y;
                    maxY = y;
                    hasY = true;
                }
                else
                {
                    if (y < minY)
                        minY = y;
                    if (y > maxY)
                        maxY = y;
                }
            }
            catch (const char* ex)
            {
                printError(cout, i, x, ex);    // Вивід помилки через функцію
                if (toFile)
                    printError(fout, i, x, ex); // Запис помилки через функцію
                errorC++;                  // Рахуємо помилки обчислень
            }
        }


        printReport(cout, count, successC, errorC, hasY, minY, maxY); // Вивід підсумкового звіту у кінці роботи програми
        if (toFile)
        {
            printReport(fout, count, successC, errorC, hasY, minY, maxY); // Звіт також записується у файл
            fout.close();
            cout << "Результати записано у файл " << fileName << ".txt" << endl;    // Тепер виводиться назва поточного файлу
        }
    }
    catch (const char* ex)
    {
        cout << "Помилка: " << ex << endl;
        return -1;
    }
    catch (...)
    {
        cout << "Невідома помилка" << endl;
        return -2;
    }

    return 0;
}