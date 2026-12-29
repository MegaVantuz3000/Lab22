#define _CRT_SECURE_NO_DEPRECATE
#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <windows.h>

typedef double (*TFun)(double);

struct Point {
    float x;
    float y;
    char name;
};
typedef struct Point Point;

// Y(x) = ln|sqrt(x^3)|, при x > 0
double funY(double x)
{
    if (x <= 0) return 0;
    return log(fabs(sqrt(x * x * x)));
}

// V(x) - кусочная функция
double funV(double x)
{
    if (x > 1) {
        double t = tan(x * x - 1);
        if (t < 0) t = -t;
        return sqrt(t);
    }
    else if (x >= 0) {
        return -2 * x;
    }
    else {
        return exp(cos(x));
    }
}

// S(x) = (x-1)/(x+1) + 1/3*((x-1)/(x+1))^3 + 1/5*((x-1)/(x+1))^5 + 1/7*((x-1)/(x+1))^7
double funS(double x)
{
    double t;
    if (x == -1) return 0;
    t = (x - 1) / (x + 1);
    return t + (1.0 / 3.0) * pow(t, 3) + (1.0 / 5.0) * pow(t, 5) + (1.0 / 7.0) * pow(t, 7);
}

// задание 1
void t_rez(TFun f, double xn, double xk, double h)
{
    double x;
    printf("    x          y\n");
    printf("----------------------\n");
    for (x = xn; x <= xk; x += h)
    {
        printf("%8.3f %10.4f\n", x, f(x));
    }
}

// построение графика
void plot(double x0, double x1, TFun f)
{
    int SCREENW = 60, SCREENH = 25;
    char screen[60][25];
    double x, y[60];
    double ymin = 0, ymax = 0;
    double hx, hy;
    int i, j, xz, yz;

    hx = (x1 - x0) / (SCREENW - 1);
    for (i = 0, x = x0; i < SCREENW; ++i, x += hx) {
        y[i] = f(x);
        if (y[i] < ymin) ymin = y[i];
        if (y[i] > ymax) ymax = y[i];
    }
    if (ymax == ymin) ymax = ymin + 1;

    hy = (ymax - ymin) / (SCREENH - 1);
    yz = (int)floor(ymax / hy + 0.5);
    xz = (int)floor((0.0 - x0) / hx + 0.5);

    for (j = 0; j < SCREENH; ++j)
        for (i = 0; i < SCREENW; ++i) {
            if (j == yz && i == xz) screen[i][j] = '+';
            else if (j == yz) screen[i][j] = '-';
            else if (i == xz) screen[i][j] = '|';
            else screen[i][j] = ' ';
        }

    for (i = 0; i < SCREENW; ++i) {
        j = (int)floor((ymax - y[i]) / hy + 0.5);
        if (j >= 0 && j < SCREENH) screen[i][j] = '*';
    }

    for (j = 0; j < SCREENH; ++j) {
        for (i = 0; i < SCREENW; ++i) putchar(screen[i][j]);
        putchar('\n');
    }
}

TFun choose_fun()
{
    int c;
    printf("Выберите функцию:\n");
    printf("1 - Y(x)\n2 - V(x)\n3 - S(x)\n");
    scanf("%d", &c);
    if (c == 1) return funY;
    if (c == 2) return funV;
    return funS;
}

// задание 2
// Операция 1: записать значения в файл с разделителем запятая
void op1(TFun f, double a, double b, double h)
{
    FILE* out = fopen("dat.txt", "wt");
    double x;
    int first = 1;
    if (out == NULL) { printf("Ошибка файла\n"); return; }
    for (x = a; x <= b; x += h) {
        if (!first) fprintf(out, ",");
        fprintf(out, "%.4f", f(x));
        first = 0;
    }
    fclose(out);
    printf("Записано в dat.txt\n");
}

// Операция 2: прочитать x из dat.txt и вычислить значения
void op2(TFun f)
{
    FILE* in = fopen("dat.txt", "rt");
    double x;
    if (in == NULL) { printf("Файл dat.txt не найден\n"); return; }
    printf("Значения функции для чисел из файла:\n");
    while (fscanf(in, "%lf", &x) == 1) {
        printf("%.4f -> %.4f\n", x, f(x));
        char ch;
        fscanf(in, "%c", &ch);
    }
    fclose(in);
}

// Операция 4: максимум функции методом золотого сечения
double golden_max(TFun f, double a, double b)
{
    double gr = 0.618;
    double c = b - gr * (b - a);
    double d = a + gr * (b - a);
    while (fabs(b - a) > 1e-6) {
        if (f(c) > f(d)) b = d;
        else a = c;
        c = b - gr * (b - a);
        d = a + gr * (b - a);
    }
    return (a + b) / 2;
}

// Операция 5: описание монотонности
void op5(TFun f, double a, double b, double h)
{
    double x, prev, cur;
    int inc = 1, dec = 1;
    prev = f(a);
    for (x = a + h; x <= b; x += h) {
        cur = f(x);
        if (cur < prev) inc = 0;
        if (cur > prev) dec = 0;
        prev = cur;
    }
    if (inc && dec) printf("Функция постоянна\n");
    else if (inc) printf("Функция возрастающая\n");
    else if (dec) printf("Функция убывающая\n");
    else printf("Функция немонотонная\n");
}

// Операция 6: массив точек Point
void op6(TFun f, double a, double b, double h)
{
    Point pts[100];
    int n = 0, i;
    double x;
    for (x = a; x <= b && n < 100; x += h) {
        pts[n].x = x;
        pts[n].y = f(x);
        pts[n].name = 'P';
        n++;
    }
    printf("Массив точек:\n");
    for (i = 0; i < n; i++)
        printf("P%d(%.2f, %.2f)  ", i, pts[i].x, pts[i].y);
    printf("\n");
}

// Операция 7: двумерный массив аргументов и значений
void op7(TFun f, double a, double b, double h)
{
    double arr[100][2];
    int n = 0, i;
    double x;
    for (x = a; x <= b && n < 100; x += h) {
        arr[n][0] = x;
        arr[n][1] = f(x);
        n++;
    }
    printf("Двумерный массив [x][y]:\n");
    for (i = 0; i < n; i++)
        printf("%.2f  %.2f\n", arr[i][0], arr[i][1]);
}

// Операция 8: размах по осям
void op8(TFun f, double a, double b, double h)
{
    double x, y, ymin = f(a), ymax = f(a);
    for (x = a; x <= b; x += h) {
        y = f(x);
        if (y < ymin) ymin = y;
        if (y > ymax) ymax = y;
    }
    printf("Размах по ординатам: %.4f\n", ymax - ymin);
    printf("Размах по абсциссам: %.4f\n", b - a);
}

void operations()
{
    TFun f = choose_fun();
    double a, b, h;
    int op;
    printf("Введите a, b, h: ");
    scanf("%lf %lf %lf", &a, &b, &h);

    printf("Операции:\n");
    printf("1-запись в файл 2-чтение из файла 3-график 4-максимум(золотое сечение)\n");
    printf("5-монотонность 6-массив Point 7-двумерный массив 8-размах\n");
    printf("Ваш выбор: ");
    scanf("%d", &op);

    switch (op) {
    case 1: op1(f, a, b, h); break;
    case 2: op2(f); break;
    case 3: plot(a, b, f); break;
    case 4: printf("Точка максимума: %.4f, значение: %.4f\n",
        golden_max(f, a, b), f(golden_max(f, a, b))); break;
    case 5: op5(f, a, b, h); break;
    case 6: op6(f, a, b, h); break;
    case 7: op7(f, a, b, h); break;
    case 8: op8(f, a, b, h); break;
    default: printf("Неверно\n");
    }
}

// индивидуальное задание 7)
double* calculate(TFun prtf, double* x, int n)
{
    static double y[100];
    int i;
    for (i = 0; i < n; i++)
        y[i] = prtf(x[i]);
    return y;
}

double find_sign_change(TFun prtf, double* x, int n)
{
    double* y = calculate(prtf, x, n);
    int i;
    for (i = 0; i < n - 1; i++)
    {
        if (y[i] * y[i + 1] < 0)
        {
            return x[i];
        }
    }
    return 0;
}

void individual_task()
{
    double x[20];
    int n = 20, i;
    TFun f;
    double res;

    printf("\nИндивидуальное задание (7)\n");
    printf("Поиск аргумента, где функция меняет знак\n\n");
    f = choose_fun();
    for (i = 0; i < n; i++)
        x[i] = -3.0 + 6.0 * i / (n - 1);

    res = find_sign_change(f, x, n);
    if (res != 0)
        printf("Функция меняет знак при x = %.4f\n", res);
    else
        printf("Смены знака не найдено (0)\n");
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "rus");

    int choice;
    double a, b, h, x;
    TFun f;

    while (1)
    {
        printf("\nМеню\n");
        printf("1 - Вычислить значение\n");
        printf("2 - Табулировать\n");
        printf("3 - Выполнить операцию\n");
        printf("4 - Индивидуальное задание (п.7)\n");
        printf("5 - Выход\n");
        printf("Ваш выбор: ");
        scanf("%d", &choice);

        if (choice == 5) break;
        f = choose_fun();
        if (choice == 1) {
            printf("Введите x: ");
            scanf("%lf", &x);
            printf("f(%.3f) = %.4f\n", x, f(x));
        }
        else if (choice == 2) {
            printf("Введите a, b, h: ");
            scanf("%lf %lf %lf", &a, &b, &h);
            t_rez(f, a, b, h);
        }
        else if (choice == 3) {
            operations();
        }
        else if (choice == 4) {
            individual_task();
        }
    }
    return 0;
}