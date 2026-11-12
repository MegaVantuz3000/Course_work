#define _CRT_SECURE_NO_DEPRECATE
#include <stdio.h>
#include <locale.h>
#include <math.h>


//Монотонная функция Y(x) = ln(x^2 + 3^(-x)) * sin(2x)
double func_Y(double x) {
    double arg = x * x + pow(3.0, -x); //Проверка одз для логарифма, аргумент должен быть > 0
    if (arg <= 0) return 0;
    return log(arg) * sin(2.0 * x);
}

//Кусочная функция V(x)
double func_V(double x) {
    if (x >= 2.5) {
        return x - 2.0;
    }
    else if (x >= -1.0 && x < 2.5) {
        return 1.0 + x * x;
    }
    else { //x <= -1.0
        //x * ln|cos(x)|
        double cos_x = cos(x);
        if (cos_x == 0) { //Аргумент логарифма должен быть > 0
            return 0;
        }
        return x * log(cos_x);
    }
}

double func_Y(double x);
double func_V(double x);
int main() {
    setlocale(LC_ALL, "ru");
    int choice;
    double x, x_start, x_end, step, y;

    printf("1. Y(x) = ln(x^2 + 3^(-x)) * sin(2x)\n");
    printf("2. V(x)\n");
    printf("Выберите функцию 1 или 2: ");
    scanf("%d", &choice);

    printf("Введите начало интервала: ");
    scanf("%lf", &x_start);

    printf("Введите конец интервала: ");
    scanf("%lf", &x_end);

    printf("Введите шаг: ");
    scanf("%lf", &step);

    if (step <= 0.0) {
        printf("Ошибка. Шаг должен быть больше нуля\n");
    }

    printf("\nТаблица значений\n");
    printf("-----------------------\n");
    printf("|    x     |    y     |\n");
    printf("-----------------------\n");
    x = x_start;
    while (x <= x_end + 0.000001) { //+0.000001 чтобы не пропустить последнюю точку из-за погрешности
        if (choice == 1) {
            y = func_Y(x);
            printf("| %8.3f | %8.3f |\n", x, y);
        }
        else if (choice == 2) {
            y = func_V(x);
            printf("| %8.3f | %8.3f |\n", x, y);
        }
        else {
            printf("Неверный выбор функции\n");
        }
        x = x + step;
    }
    printf("-----------------------\n");

    printf("\nГрафик\n");
    x = x_start;
    while (x <= x_end + 0.000001) {
        if (choice == 1) y = func_Y(x);
        else y = func_V(x);

        if (y != 0) {
            printf("%6.2f | ", x);
            int stars = (int)(fabs(y) * 2); //1 звездочка = 0,5 по оси y

            if (y < 0) {
                for (int i = 0; i < 10 - stars; i++) printf(" ");
                for (int i = 0; i < stars; i++) printf("*");
                printf("|\n");
            }
            else {
                printf("          |");
                for (int i = 0; i < stars; i++) printf("*");
                printf("\n");
            }
        }
        else {
            printf("%6.2f | Нет значения\n", x);
        }
        x = x + step;
    }
    return 0;
}

