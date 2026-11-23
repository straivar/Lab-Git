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

void printResult(ostream& out, int index, double x, double y)
{
    out << index << ": x = " << x << "\t"
        << "\t y = " << y << endl;
}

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

                inputSuccess = true;
            }
            catch (const char* ex) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Error: " << ex << "\nPlease enter the data again." << endl;
            }
        }

        cout << "Save the results to a file? (yes/no): ";
        cin >> answer;
        checkValidInput();

        bool toFile = (answer == "yes" || answer == "y" ||
            answer == "Y" || answer == "YES" || answer == "Yes");

        ofstream fout;
        string fileName = "results";


        if (toFile)
        {
            cout << "The records will be saved to a file (results.txt). Change the file name? (yes/no): ";
            cin >> answer;
            if (answer == "yes" || answer == "y" || answer == "Y" || answer == "YES" || answer == "Yes") {
                cout << "File name (Example: my_results): ";
                cin >> fileName;
                checkValidInput();
            }
            fout.open(fileName + ".txt");
            if (!fout.is_open())
            {
                throw "Error opening file";
            }
            fout << "Input data: a = " << a << ", b = " << b << ", h = " << h << ", n = " << n << "\nCalculation results:" << endl;
        }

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
                count++;
                double y = calcY(x, n);
                printResult(cout, i, x, y);
                successC++;

                if (toFile)
                    printResult(fout, i, x, y);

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
                printError(cout, i, x, ex);
                if (toFile)
                    printError(fout, i, x, ex);
                errorC++;
            }
        }


        printReport(cout, count, successC, errorC, hasY, minY, maxY);
        if (toFile)
        {
            printReport(fout, count, successC, errorC, hasY, minY, maxY);
            fout.close();
            cout << "Results saved to file " << fileName << ".txt" << endl;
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