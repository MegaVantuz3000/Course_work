#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

typedef double (*Func)(double);

// Y(x) = ln(x^2 + 3^(-x)) * sin(2x)
double func_Y(double x) {
    double arg = x * x + pow(3.0, -x);
    if (arg <= 0) {
        printf("Вне ОДЗ: аргумент логарифма <= 0\n");
        return 0;
    }
    return log(arg) * sin(2.0 * x);
}

// V(x) - кусочная функция
double func_V(double x) {
    if (x >= 2.5)
        return x - 2.0;
    else if (x >= -1.0)
        return 1.0 + x * x;
    else {
        double c = fabs(cos(x));
        if (c <= 0) { // ln(0) не существует
            printf("Вне ОДЗ: ln|cos(x)| не определён\n");
            return 0;
        }
        return x * log(c);
    }
}

int print_table(Func f, double a, double b, double step) {
    printf("\nТаблица значений\n");
    printf("-----------------------\n");
    printf("|    x     |    y     |\n");
    printf("-----------------------\n");
    for (double x = a; x <= b; x += step) {
        double y = f(x);
        printf("| %8.3f | %8.3f |\n", x, y);
    }
    printf("-----------------------\n");
    return 1;
}

int print_graph(Func f, double a, double b, double step) {
    printf("\nГрафик\n");
    for (double x = a; x <= b; x += step) {
        double y = f(x);
        int stars = (int)(fabs(y) * 2);
        if (stars > 50) stars = 50; //максимальная длина строки графика
        printf("%6.2f | ", x);
        if (y < 0) {
            for (int i = 0; i < 50 - stars; i++) printf(" ");
            for (int i = 0; i < stars; i++) printf("*");
            printf("|\n");
        }
        else {
            for (int i = 0; i < 50; i++) printf(" ");
            for (int i = 0; i < stars; i++) printf("*");
            printf("\n");
        }
    }
    return 1;
}

// а) расчёт для набора значений x, введённых пользователем
int calc_set(Func f, int n) {
    printf("\nТаблица значений\n");
    printf("-----------------------\n");
    printf("|    x     |    y     |\n");
    printf("-----------------------\n");
    for (int i = 0; i < n; i++) {
        double x;
        printf("Введите x: ");
        scanf("%lf", &x);
        double y = f(x);
        printf("| %8.3f | %8.3f |\n", x, y);
    }
    printf("-----------------------\n");
    return n;
}

// б) расчёт от xmin с шагом dx, n значений (n=10)
int calc_step(Func f, double xmin, double dx, int n) {
    printf("\nТаблица значений\n");
    printf("-----------------------\n");
    printf("|    x     |    y     |\n");
    printf("-----------------------\n");
    double x = xmin;
    for (int i = 0; i < n; i++) {
        double y = f(x);
        printf("| %8.3f | %8.3f |\n", x, y);
        x += dx;
    }
    printf("-----------------------\n");
    return n;
}

// в) расчёт для N случайных значений в интервале
int calc_random(Func f, double xmin, double xmax, int n) {
    srand(time(NULL));
    printf("\nТаблица случайных значений\n");
    printf("-----------------------\n");
    printf("|    x     |    y     |\n");
    printf("-----------------------\n");
    for (int i = 0; i < n; i++) {
        double x = xmin + (double)rand() / RAND_MAX * (xmax - xmin);
        double y = f(x);
        printf("| %8.3f | %8.3f |\n", x, y);
    }
    printf("-----------------------\n");
    return n;
}

int main() {
    setlocale(LC_ALL, "ru");
    int action, fn, n;
    double x, x_start, x_end, step, xmin, dx, xmax;

    do {
        printf("\nМеню:\n");
        printf("1. Вычислить функцию в точке\n");
        printf("2. Табулирование (таблица)\n");
        printf("3. График\n");
        printf("4. Расчёт для набора значений x (ввод вручную)\n");
        printf("5. Расчёт от xmin с шагом dx, n значений\n");
        printf("6. Расчёт для N случайных значений в интервале\n");
        printf("0. Выход\n");
        printf("Выберите: ");
        scanf("%d", &action);

        if (action == 0) break;

        printf("Функция: 1 - Y(x), 2 - V(x): ");
        scanf("%d", &fn);

        Func f = (fn == 1) ? func_Y : func_V;

        switch (action) {
        case 1:
            printf("Введите x: ");
            scanf("%lf", &x);
            printf("y = %8.3f\n", f(x));
            break;

        case 2:
            printf("Начало интервала: ");
            scanf("%lf", &x_start);
            printf("Конец интервала: ");
            scanf("%lf", &x_end);
            printf("Шаг: ");
            scanf("%lf", &step);
            print_table(f, x_start, x_end, step);
            break;

        case 3:
            printf("Начало интервала: ");
            scanf("%lf", &x_start);
            printf("Конец интервала: ");
            scanf("%lf", &x_end);
            printf("Шаг: ");
            scanf("%lf", &step);
            print_graph(f, x_start, x_end, step);
            break;

        case 4:
            printf("Сколько значений x ввести? ");
            scanf("%d", &n);
            calc_set(f, n);
            break;

        case 5:
            printf("Введите xmin: ");
            scanf("%lf", &xmin);
            printf("Введите шаг dx: ");
            scanf("%lf", &dx);
            printf("Сколько значений (n)? ");
            scanf("%d", &n);
            calc_step(f, xmin, dx, n);
            break;

        case 6:
            printf("Введите xmin: ");
            scanf("%lf", &xmin);
            printf("Введите xmax: ");
            scanf("%lf", &xmax);
            printf("Сколько случайных значений (N)? ");
            scanf("%d", &n);
            calc_random(f, xmin, xmax, n);
            break;

        default:
            printf("Нет такого пункта\n");
        }
    } while (action != 0);

    return 0;
}
