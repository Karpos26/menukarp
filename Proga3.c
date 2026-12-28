#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>

double func(double x) { return x*x*x + x*x - 5*x + 1; }

double prim(double x) { return (pow(x, 4)/4.0) + (pow(x, 3)/3.0) - 2.5*x*x + x; }

double integ(double a, double b, double h) {
    double s = 0;
    for (double x = a; x < b; x += h) {
        double mid = x + h / 2.0;
        s += func(mid) * h; // Вызов переименованной func
    }
    return s;
}

double find_root(double left, double right) {
    double mid;
    while ((right - left) > 0.000001) {
        mid = (left + right) / 2.0;
        if (func(left) * func(mid) <= 0) { // Вызов переименованной func
            right = mid;
        } else {
            left = mid;
        }
    }
    return (left + right) / 2.0;
}

void print_zero_points() {
    printf("Точки перехода через y = 0 (корни функции):\n");
    int k = 0;
    double step = 1.0;
    double left = 0.0, right = step;
    while (right < 1000000) {
        if (func(left) * func(right) <= 0) { // Вызов переименованной func
            double root = find_root(left, right); // Вызов переименованной find_root
            printf("  x%d = %.5lf\n", k++, root);
        }
        left = right;
        right = right + step;
        step = step * 2;
    }

    step = 1.0;
    right = 0.0;
    left = -step;
    while (left > -1000000) {
        if (func(left) * func(right) <= 0) { // Вызов переименованной func
            double root = find_root(left, right); // Вызов переименованной find_root
            printf("  x%d = %.5lf\n", k++, root);
        }
        right = left;
        left = left - step;
        step = step * 2;
    }

    if (k == 0) {
        printf("  Корней не найдено.\n");
    }
}

int main() {
    system("chcp 1251 > nul");

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);

    int c = 1, ch;
    int run = 1;
    double a = 0, b = 0, h = 0, i_val = 0, e_val = 0;
    int has_ab = 0, has_h = 0;

    const char *menu_text[] = {
        "1. Ввод пределов",
        "2. Ввод шага",
        "3. Информация",
        "4. Расчет интеграла",
        "5. Точное значение",
        "6. Погрешность",
        "7. Выход"
    };

    while (run) {
        system("cls");
        for (int i = 0; i < 7; i++) {
            if (c == i + 1) {
                printf("\033[47;30m%s\033[0m\n", menu_text[i]);
            } else {
                printf("%s\n", menu_text[i]);
            }
        }

        ch = _getch();

        if (ch == 224) {
            ch = _getch();
            if (ch == 72) { c--; if (c < 1) c = 7; }
            if (ch == 80) { c++; if (c > 7) c = 1; }
        }
        else if (ch == 13) {
            system("cls");
            switch (c) {
                case 1:
                    print_zero_points();
                    printf("\nВведите пределы a и b: ");
                    scanf("%lf %lf", &a, &b);
                    while (getchar() != '\n');
                    // Используем func для проверки
                    if (a >= b) {
                        printf("Ошибка: a должно быть меньше b!\n"); has_ab = 0;
                    } else if (func(a) < -0.0001 || func(b) < -0.0001) {
                        printf("Ошибка: точки в отрицательной зоне!\n"); has_ab = 0;
                    } else {
                        has_ab = 1;
                    }
                    break;
                case 2:
                    printf("Введите шаг h: "); scanf("%lf", &h);
                    while (getchar() != '\n');
                    if (h <= 0) { printf("Ошибка!\n"); has_h = 0; }
                    else has_h = 1;
                    break;
                case 3:
                    printf("Функция: y = x^3 + x^2 - 5x + 1\n");
                    printf("Метод: средних прямоугольников.\n\n");
                    print_zero_points();
                    break;
                case 4:
                    if (has_ab && has_h) {
                        i_val = integ(a, b, h); // Вызов переименованной integ
                        printf("Приближенное значение: %.5lf\n", i_val);
                    }
                    else printf("Сначала введите данные!\n");
                    break;
                case 5:
                    if (has_ab) {
                        e_val = prim(b) - prim(a); // Вызов переименованной prim
                        printf("Точное: %.5lf\n", e_val);
                    }
                    else printf("Сначала введите пределы!\n");
                    break;
                case 6:
                    if (has_ab && has_h) {
                        i_val = integ(a, b, h); // Вызов переименованной integ
                        e_val = prim(b) - prim(a); // Вызов переименованной prim
                        printf("Абсолютная погрешность: %.5lf\n", fabs(i_val - e_val));
                        if (e_val != 0) printf("Относительная: %.2lf%%\n", fabs(i_val - e_val) / fabs(e_val) * 100);
                    }
                    else printf("Сначала введите данные!\n");
                    break;
                case 7:
                    run = 0; return 0;
            }
            printf("\nНажмите любую клавишу...");
            _getch();
        }
    }
    return 0;
}
