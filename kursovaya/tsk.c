#define _CRT_SECURE_NO_DEPRECATE
#include <stdio.h>
#include <locale.h>
#include <math.h>
#include <stdlib.h> // для rand(), srand()
#include <time.h> // для time()

typedef double (*Func)(double);
double func_Y(double x);
double func_V(double x);
int read_int(const char* msg, int min, int max);
double read_double(const char* msg);
void print_table(Func f, double x_start, double x_end, double step, int type);
void print_graph(Func f, double x_start, double x_end, double step, int type);
void calc_set(Func f);
void calc_step(Func f);
void calc_random(Func f);

// Y(x) = ln(x^2 + 3^(-x)) * sin(2x)
double func_Y(double x) {
    double arg = x * x + pow(3.0, -x);
    if (arg <= 0) return NAN; // вне ОДЗ: возвращаем нет значения
    return log(arg) * sin(2.0 * x);
}

// Кусочная V(x)
double func_V(double x) {
    if (x >= 2.5)
        return x - 2.0;
    else if (x >= -1.0)
        return 1.0 + x * x;
    else { // x < -1: x * ln|cos x|
        double c = fabs(cos(x));
        if (c == 0) return NAN; // ln(0) не существует
        return x * log(c);
    }
}

int read_int(const char* msg, int min, int max) {
    int v;
    while (1) {
        printf("%s", msg);
        if (scanf("%d", &v) == 1 && v >= min && v <= max)
            return v;
        printf("Неверный ввод. Повторите.\n");
        while (getchar() != '\n'); // чистка буфера
    }
}

double read_double(const char* msg) {
    double v;
    while (1) {
        printf("%s", msg);
        if (scanf("%lf", &v) == 1)
            return v;
        printf("Неверный ввод. Повторите.\n");
        while (getchar() != '\n');
    }
}

void print_table(Func f, double x_start, double x_end, double step, int type) {
    double a = x_start, b = x_end;
    if (type == 2 || type == 4) a += step; // левая граница открыта (g;h]
    if (type == 3 || type == 4) b -= step; // правая граница открыта [g;h)

    printf("\nТаблица значений\n");
    printf("-----------------------\n");
    printf("|    x     |    y     |\n");
    printf("-----------------------\n");
    for (double x = a; x <= b + 1e-6; x += step) {
        double y = f(x);
        if (isnan(y))
            printf("| %8.3f | нет знач. |\n", x);
        else
            printf("| %8.3f | %8.3f |\n", x, y);
    }
    printf("-----------------------\n");
}

void print_graph(Func f, double x_start, double x_end, double step, int type) {
    double a = x_start, b = x_end;
    if (type == 2 || type == 4) a += step;
    if (type == 3 || type == 4) b -= step;

    printf("\nГрафик\n");
    for (double x = a; x <= b + 1e-6; x += step) {
        double y = f(x); // вызов через указатель
        if (isnan(y)) {
            printf("%6.2f | нет значения\n", x);
            continue;
        }
        int stars = (int)(fabs(y) * 2); //1 звёздочка = 0,5
        if (stars > 10) stars = 10; //чтобы строка не вылезала за 10 символов

        printf("%6.2f | ", x);
        if (y < 0) {
            for (int i = 0; i < 10 - stars; i++) printf(" ");
            for (int i = 0; i < stars; i++) printf("*");
            printf("|\n");
        }
        else {
            for (int i = 0; i < 10; i++) printf(" ");
            for (int i = 0; i < stars; i++) printf("*");
            printf("\n");
        }
    }
}
// пз 2
// а) расчёт для набора значений x, введённых пользователем
void calc_set(Func f) {
    int n = read_int("Сколько значений x ввести? ", 1, 100);

    printf("\nТаблица значений\n");
    printf("-----------------------\n");
    printf("|    x     |    y     |\n");
    printf("-----------------------\n");

    for (int i = 0; i < n; i++) {
        double x = read_double("Введите x: ");
        double y = f(x);
        if (isnan(y))
            printf("| %8.3f | нет знач. |\n", x);
        else
            printf("| %8.3f | %8.3f |\n", x, y);
    }
    printf("-----------------------\n");
}

// б) расчёт от xmin с шагом dx, n значений (n=10)
void calc_step(Func f) {
    double xmin = read_double("Введите xmin: ");
    double dx = read_double("Введите шаг dx (> 0): ");
    if (dx <= 0) {
        printf("Шаг должен быть больше нуля.\n");
        return;
    }
    int n = read_int("Сколько значений (n)? ", 1, 100);

    printf("\nТаблица значений\n");
    printf("-----------------------\n");
    printf("|    x     |    y     |\n");
    printf("-----------------------\n");

    double x = xmin;
    for (int i = 0; i < n; i++) {
        double y = f(x);
        if (isnan(y))
            printf("| %8.3f | нет знач. |\n", x);
        else
            printf("| %8.3f | %8.3f |\n", x, y);
        x += dx;
    }
    printf("-----------------------\n");
}

// в) расчёт для N случайных значений в интервале
void calc_random(Func f) {
    double xmin = read_double("Введите xmin: ");
    double xmax = read_double("Введите xmax: ");
    if (xmin >= xmax) {
        printf("xmin должно быть меньше xmax.\n");
        return;
    }
    int n = read_int("Сколько случайных значений (N)? ", 1, 100);

    srand(time(NULL)); // инициализация генератора случайных чисел

    printf("\nТаблица случайных значений\n");
    printf("-----------------------\n");
    printf("|    x     |    y     |\n");
    printf("-----------------------\n");

    for (int i = 0; i < n; i++) {                     // вычисляем длину интервала min-max=-2-(-2)=4
        double x = xmin + (double)rand() / RAND_MAX * (xmax - xmin); // Генерируем случайное число от xmin до xmax
                  // сдвигаем диапазон от [0;длина] до [xmin;xmax]
        double y = f(x);                                            // (double)rand() / RAND_MAX - перевод случ числа в диап от 0 до 1
        if (isnan(y))                                              // 16383/32767=0.5 (RAND_MAX=32767)
            printf("| %8.3f | нет знач. |\n", x);
        else
            printf("| %8.3f | %8.3f |\n", x, y);
    }
    printf("-----------------------\n");
}

int main() {
    setlocale(LC_ALL, "ru");
    int action;
    do {
        printf("\nМеню:\n");
        printf("1. Вычислить функцию в точке\n");
        printf("2. Табулирование (таблица)\n");
        printf("3. График\n");
        printf("4. Расчёт для набора значений x (ввод вручную)\n");
        printf("5. Расчёт от xmin с шагом dx, n значений\n");
        printf("6. Расчёт для N случайных значений в интервале\n");
        printf("0. Выход\n");
        action = read_int("Выберите: ", 0, 6);
        if (action == 0) break;
        int fn = read_int("Функция: 1 - Y(x), 2 - V(x): ", 1, 2);
        Func f = (fn == 1) ? func_Y : func_V;
        if (action == 1) {
            double x = read_double("Введите x: ");
            double y = f(x);
            if (isnan(y)) printf("Значение вне ОДЗ\n");
            else printf("y = %8.3f\n", y);
            continue;
        }
        if (action == 2 || action == 3) {
            double x_start = read_double("Начало интервала: ");
            double x_end = read_double("Конец интервала: ");
            if (x_start >= x_end) {
                printf("Начало должно быть меньше конца.\n");
                continue;
            }
            double step;
            while (1) {
                step = read_double("Шаг (> 0): ");
                if (step > 0) break;
                printf("Шаг должен быть больше нуля.\n");
            }
            int type = read_int("Промежуток: 1-[a,b] 2-(a,b] 3-[a,b) 4-(a,b): ", 1, 4);
            if (action == 2) print_table(f, x_start, x_end, step, type);
            else print_graph(f, x_start, x_end, step, type);
            continue;
        }
        // подзадача 2
        if (action == 4) calc_set(f);
        else if (action == 5) calc_step(f);
        else if (action == 6) calc_random(f);
    } while (1);
    return 0;
}
