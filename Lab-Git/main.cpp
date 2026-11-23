#include <iostream>
#include <fstream>
#include <windows.h>
#include <string>
using namespace std;

void checkValidInput()
{
    if (cin.fail() || cin.peek() != '\n')
    {
        throw "Invalid input";
    }
}

void checkValidParams(double a, double b, double h, int n)
{
    if (b <= a || h <= 0 || n < 2)
    {
        throw "Invalid data entered";
    }
}

double calcY(double x, int n)
{
    double y;

    if (n < 2)
    {
        throw "Invalid value of n";
    }

    if (x <= 0)
    {
        y = 1.0;

        for (int i = 1; i <= n; i++)
        {
            y *= (i * i + i);
        }
    }
    else
    {
        y = 0.0;

        for (int i = 1; i <= n; i++)
        {
            for (int j = 1; j <= n; j++)
            {
                if (i + j == 0)
                {
                    throw "Division by zero";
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
    out << "\nProgram report:" << endl;
    out << "Total points: " << count << endl;
    out << "Calculated successfully: " << successCount << endl;
    out << "Errors: " << errorCount << endl;

    if (hasY)
    {
        out << "Minimum y: " << minY << endl;
        out << "Maximum y: " << maxY << endl;
    }
    else
    {
        out << "No y value was calculated" << endl;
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
        << "\tError: " << error << endl;
}

int main()
{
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
                cout << "Enter a: ";
                cin >> a;
                checkValidInput();

                cout << "Enter b (b > a): ";
                cin >> b;
                checkValidInput();

                cout << "Enter h > 0: ";
                cin >> h;
                checkValidInput();

                cout << "Enter n (n >= 2): ";
                cin >> n;
                checkValidInput();
                checkValidParams(a, b, h, n);

                inputSuccess = true;    // якщо дані коректні, виходимо з циклу
            }
            catch (const char* ex) {
                cin.clear();             //скидаємо стан помилки потоку cin
                cin.ignore(1000, '\n');  // очищаємо буфер від некоректних символів
                cout << "Error: " << ex << "\nPlease enter the data again." << endl;
            }
        }

        cout << "Save the results to a file? (yes/no): ";
        cin >> answer;
        checkValidInput();

        bool toFile = (answer == "yes" || answer == "y" ||
            answer == "Y" || answer == "YES" || answer == "Yes");

        ofstream fout;
        string fileName = "results";    // назва файлу тепер зберігається у змінній


        if (toFile)
        {
            // користувач може змінити назву файлу
            cout << "The records will be saved to a file (results.txt). Change the file name? (yes/no): ";
            cin >> answer;
            if (answer == "yes" || answer == "y" || answer == "Y" || answer == "YES" || answer == "Yes") {
                cout << "File name (Example: my_results): ";
                cin >> fileName;
                checkValidInput();
            }
            fout.open(fileName + ".txt");    // Назва тепер береться зі змінної
            if (!fout.is_open())
            {
                throw "Error opening file";
            }
            fout << "Input data: a = " << a << ", b = " << b << ", h = " << h << ", n = " << n << "\nCalculation results:" << endl; // Запис введених даних у файл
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
            cout << "Results saved to file " << fileName << ".txt" << endl;    // Тепер виводиться назва поточного файлу
        }
    }
    catch (const char* ex)
    {
        cout << "Error: " << ex << endl;
        return -1;
    }
    catch (...)
    {
        cout << "Unknown error" << endl;
        return -2;
    }

    return 0;
}