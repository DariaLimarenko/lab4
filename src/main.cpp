#include <iostream>
#include <cmath>
#include <iomanip>
#include <fstream>
#include <vector>
#include <string>
#include <map>

using namespace std;

// Исходная функция
double f(double x) {
    return x*x - log(x + 1);
}

// Производная функции
double df(double x) {
    return 2*x - 1/(x + 1);
}

// Функция для метода простых итераций: x = φ(x)
double phi(double x) {
    return sqrt(log(x + 1));
}

// Структура для хранения результатов метода
struct MethodResult {
    vector<vector<double>> iterations;
    double root;
    double function_value;
    int iteration_count;
};

// Метод половинного деления
MethodResult bisection_method(double a, double b, double epsilon) {
    MethodResult result;
    result.iterations.clear();
    int iteration = 0;
    double c, fa, fc;

    cout << "Метод половинного деления (ε = " << epsilon << "):" << endl;
    cout << "n\t a\t\t b\t\t c\t\t f(c)\t\t Интервал" << endl;

    while ((b - a) > 2 * epsilon && iteration < 100) {
        c = (a + b) / 2;
        fa = f(a);
        fc = f(c);

        vector<double> row = {static_cast<double>(iteration), a, b, c, fc, b - a};
        result.iterations.push_back(row);

        cout << iteration << "\t " << a << "\t " << b << "\t " << c << "\t " << fc << "\t [" << a << ", " << b << "]" << endl;

        if (fa * fc < 0) {
            b = c;
        } else {
            a = c;
        }

        iteration++;
    }

    c = (a + b) / 2;
    vector<double> final_row = {static_cast<double>(iteration), a, b, c, f(c), b - a};
    result.iterations.push_back(final_row);

    result.root = c;
    result.function_value = f(c);
    result.iteration_count = iteration;

    cout << "Результат: x = " << c << ", f(x) = " << f(c) << ", итераций: " << iteration << endl << endl;

    return result;
}

// Метод простых итераций
MethodResult simple_iteration_method(double x0, double epsilon) {
    MethodResult result;
    result.iterations.clear();
    int iteration = 0;
    double x_prev = x0, x_next;
    double delta;

    cout << "Метод простых итераций (ε = " << epsilon << "):" << endl;
    cout << "n\t x_n\t\t x_{n+1}\t\t |x_{n+1} - x_n|\t f(x_{n+1})" << endl;

    // Первая итерация
    x_next = phi(x_prev);
    delta = fabs(x_next - x_prev);
    vector<double> row = {static_cast<double>(iteration), x_prev, x_next, delta, f(x_next)};
    result.iterations.push_back(row);
    cout << iteration << "\t " << x_prev << "\t " << x_next << "\t " << delta << "\t " << f(x_next) << endl;

    x_prev = x_next;
    iteration++;

    while (delta > epsilon && fabs(f(x_next)) > epsilon && iteration < 100) {
        x_next = phi(x_prev);
        delta = fabs(x_next - x_prev);

        vector<double> row = {static_cast<double>(iteration), x_prev, x_next, delta, f(x_next)};
        result.iterations.push_back(row);

        cout << iteration << "\t " << x_prev << "\t " << x_next << "\t " << delta << "\t " << f(x_next) << endl;

        x_prev = x_next;
        iteration++;
    }

    result.root = x_next;
    result.function_value = f(x_next);
    result.iteration_count = iteration;

    cout << "Результат: x = " << x_next << ", f(x) = " << f(x_next) << ", итераций: " << iteration << endl << endl;

    return result;
}

// Метод Ньютона
MethodResult newton_method(double x0, double epsilon) {
    MethodResult result;
    result.iterations.clear();
    int iteration = 0;
    double x_prev = x0, x_next;
    double delta;

    cout << "Метод Ньютона (ε = " << epsilon << "):" << endl;
    cout << "n\t x_n\t\t x_{n+1}\t\t |x_{n+1} - x_n|\t f(x_{n+1})" << endl;

    // Первая итерация
    if (fabs(df(x_prev)) < 1e-15) {
        cout << "Ошибка: производная близка к нулю!" << endl;
        return result;
    }

    x_next = x_prev - f(x_prev) / df(x_prev);
    delta = fabs(x_next - x_prev);

    vector<double> row = {static_cast<double>(iteration), x_prev, x_next, delta, f(x_next)};
    result.iterations.push_back(row);
    cout << iteration << "\t " << x_prev << "\t " << x_next << "\t " << delta << "\t " << f(x_next) << endl;

    x_prev = x_next;
    iteration++;

    while (delta > epsilon && fabs(f(x_next)) > epsilon && iteration < 100) {
        if (fabs(df(x_prev)) < 1e-15) {
            cout << "Ошибка: производная близка к нулю!" << endl;
            break;
        }

        x_next = x_prev - f(x_prev) / df(x_prev);
        delta = fabs(x_next - x_prev);

        vector<double> row = {static_cast<double>(iteration), x_prev, x_next, delta, f(x_next)};
        result.iterations.push_back(row);

        cout << iteration << "\t " << x_prev << "\t " << x_next << "\t " << delta << "\t " << f(x_next) << endl;

        x_prev = x_next;
        iteration++;
    }

    result.root = x_next;
    result.function_value = f(x_next);
    result.iteration_count = iteration;

    cout << "Результат: x = " << x_next << ", f(x) = " << f(x_next) << ", итераций: " << iteration << endl << endl;

    return result;
}

// Функция для записи результатов в отдельный CSV файл (без комментариев)
void write_to_separate_csv(const string& filename, const MethodResult& result, const string& method_name, int precision) {
    ofstream file(filename);

    if (file.is_open()) {
        // Заголовки столбцов без комментариев
        if (method_name == "Bisection") {
            file << "n,a,b,c,f(c),Interval" << endl;
            for (const auto& row : result.iterations) {
                file << fixed << setprecision(precision)
                     << static_cast<int>(row[0]) << ","
                     << row[1] << "," << row[2] << "," << row[3] << ","
                     << row[4] << "," << row[5] << endl;
            }
        } else {
            file << "n,x_n,x_{n+1},|x_{n+1}-x_n|,f(x_{n+1})" << endl;
            for (const auto& row : result.iterations) {
                file << fixed << setprecision(precision)
                     << static_cast<int>(row[0]) << ","
                     << row[1] << "," << row[2] << "," << row[3] << "," << row[4] << endl;
            }
        }

        file.close();
    }
}

// Функция для создания сводной таблицы результатов
void create_summary_csv(const map<string, MethodResult>& results_1e6, const map<string, MethodResult>& results_1e11) {
    ofstream file("summary_results.csv");

    if (file.is_open()) {
        file << "Method,Epsilon,Root,f(Root),Iterations,Precision" << endl;

        // Результаты для ε = 1e-6
        file << "Bisection,1e-6," << fixed << setprecision(6)
             << results_1e6.at("Bisection").root << ","
             << results_1e6.at("Bisection").function_value << ","
             << results_1e6.at("Bisection").iteration_count << ",6" << endl;

        file << "Simple Iteration,1e-6," << fixed << setprecision(6)
             << results_1e6.at("Simple").root << ","
             << results_1e6.at("Simple").function_value << ","
             << results_1e6.at("Simple").iteration_count << ",6" << endl;

        file << "Newton,1e-6," << fixed << setprecision(6)
             << results_1e6.at("Newton").root << ","
             << results_1e6.at("Newton").function_value << ","
             << results_1e6.at("Newton").iteration_count << ",6" << endl;

        // Результаты для ε = 1e-11
        file << "Bisection,1e-11," << fixed << setprecision(11)
             << results_1e11.at("Bisection").root << ","
             << results_1e11.at("Bisection").function_value << ","
             << results_1e11.at("Bisection").iteration_count << ",11" << endl;

        file << "Simple Iteration,1e-11," << fixed << setprecision(11)
             << results_1e11.at("Simple").root << ","
             << results_1e11.at("Simple").function_value << ","
             << results_1e11.at("Simple").iteration_count << ",11" << endl;

        file << "Newton,1e-11," << fixed << setprecision(11)
             << results_1e11.at("Newton").root << ","
             << results_1e11.at("Newton").function_value << ","
             << results_1e11.at("Newton").iteration_count << ",11" << endl;

        file.close();
    }
}

// Функция для вывода сравнения итераций
void print_iteration_comparison(const map<string, MethodResult>& results_1e6, const map<string, MethodResult>& results_1e11) {
    cout << "==========================================" << endl;
    cout << "СРАВНЕНИЕ КОЛИЧЕСТВА ИТЕРАЦИЙ" << endl;
    cout << "==========================================" << endl;
    cout << "Метод\t\t\t ε=1e-6\t\t ε=1e-11\t Отношение" << endl;
    cout << "----------------------------------------------------------" << endl;

    for (const auto& method_name : {"Bisection", "Simple", "Newton"}) {
        int iter_1e6 = results_1e6.at(method_name).iteration_count;
        int iter_1e11 = results_1e11.at(method_name).iteration_count;
        double ratio = static_cast<double>(iter_1e11) / iter_1e6;

        string method_display;
        if (method_name == "Bisection") method_display = "Половинное деление";
        else if (method_name == "Simple") method_display = "Простые итерации";
        else method_display = "Ньютона";

        cout << method_display << "\t\t " << iter_1e6 << "\t\t " << iter_1e11 << "\t\t " << fixed << setprecision(2) << ratio << endl;
    }

    cout << endl;
    cout << "АНАЛИЗ СХОДИМОСТИ:" << endl;
    cout << "- Метод половинного деления: линейная сходимость" << endl;
    cout << "- Метод простых итераций: линейная сходимость" << endl;
    cout << "- Метод Ньютона: квадратичная сходимость" << endl;
    cout << endl;
}

int main() {
    // Параметры для методов
    double a = 0.5, b = 1.0;
    double x0_simple = 0.8;
    double x0_newton = 0.8;

    // Точности
    double epsilon1 = 1e-6;
    double epsilon2 = 1e-11;

    // Хранилища результатов
    map<string, MethodResult> results_1e6;
    map<string, MethodResult> results_1e11;

    cout << "ЛАБОРАТОРНАЯ РАБОТА №4. ЧАСТЬ 1" << endl;
    cout << "Уравнение: x² - ln(x+1) = 0" << endl;
    cout << "==========================================" << endl << endl;

    // Вычисления с точностью ε = 1e-6
    cout << "ТОЧНОСТЬ ε = " << epsilon1 << endl;
    cout << "==========================================" << endl;

    results_1e6["Bisection"] = bisection_method(a, b, epsilon1);
    results_1e6["Simple"] = simple_iteration_method(x0_simple, epsilon1);
    results_1e6["Newton"] = newton_method(x0_newton, epsilon1);

    // Вычисления с точностью ε = 1e-11
    cout << "ТОЧНОСТЬ ε = " << epsilon2 << endl;
    cout << "==========================================" << endl;

    results_1e11["Bisection"] = bisection_method(a, b, epsilon2);
    results_1e11["Simple"] = simple_iteration_method(x0_simple, epsilon2);
    results_1e11["Newton"] = newton_method(x0_newton, epsilon2);

    // Вывод сравнения итераций
    print_iteration_comparison(results_1e6, results_1e11);

    // Запись в 6 отдельных CSV файлов с 6 знаками после запятой
    write_to_separate_csv("bisection_6_digits.csv", results_1e6["Bisection"], "Bisection", 6);
    write_to_separate_csv("simple_iteration_6_digits.csv", results_1e6["Simple"], "Simple", 6);
    write_to_separate_csv("newton_6_digits.csv", results_1e6["Newton"], "Newton", 6);

    // Запись в 6 отдельных CSV файлов с 11 знаками после запятой
    write_to_separate_csv("bisection_11_digits.csv", results_1e11["Bisection"], "Bisection", 11);
    write_to_separate_csv("simple_iteration_11_digits.csv", results_1e11["Simple"], "Simple", 11);
    write_to_separate_csv("newton_11_digits.csv", results_1e11["Newton"], "Newton", 11);

    // Создание сводной таблицы
    create_summary_csv(results_1e6, results_1e11);

    cout << "Результаты сохранены в файлы:" << endl;
    cout << "ОТДЕЛЬНЫЕ ТАБЛИЦЫ:" << endl;
    cout << "- bisection_6_digits.csv" << endl;
    cout << "- simple_iteration_6_digits.csv" << endl;
    cout << "- newton_6_digits.csv" << endl;
    cout << "- bisection_11_digits.csv" << endl;
    cout << "- simple_iteration_11_digits.csv" << endl;
    cout << "- newton_11_digits.csv" << endl;
    cout << endl;
    cout << "СВОДНАЯ ТАБЛИЦА:" << endl;
    cout << "- summary_results.csv" << endl;

    return 0;
}
