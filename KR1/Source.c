#define _CRT_SECURE_NO_WARNINGS
#define _USE_MATH_DEFINES 
#include <locale.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define ERR_VAL -999999.0 // код ошибки для ОДЗ
#define EPS 1e-7 // погрешность

double Y(double x);
double V(double x);
typedef double (*FuncPtr)(double); // указатель на функцию (передаем Y или V в другие функции)

double calc_safe(FuncPtr func, double x);

int generate_grid(double start, double end, double step, int int_type, double** x_arr);

double* tabl_func(FuncPtr func, double* x_arr, int count);
void sort_func(double* arr, int size, char c);

double calc_func(double* arr, int size);
int find_func(double* arr, double target, int size);


int main()
{
    setlocale(LC_ALL, "RUS");

    // для подазадачи 2, вариант 18

    int stime;
    long ltime;
    ltime = time(NULL);
    stime = (unsigned)ltime / 2;
    srand(stime); // генератор случайных чисел работает от системного времени

    // подзадача 1, вариант 18

    int main_choice;
    FuncPtr current_func = NULL;
    const char* func_name = "";

    while (1)
    {
        printf("\n\n\n1. функция Y(x)\n");
        printf("2. функция V(x)\n");
        printf("3. демонстрация массива для Y(x)\n");
        printf("4. демонстрация массива для V(x)\n");
        printf("5. работа с файлами для Y(x)\n");
        printf("6. работа с файлами для V(x)\n");
        printf("0. выход\n");
        printf("выберите функцию: ");

        if (scanf("%d", &main_choice) != 1)
        {
            printf("ошибка ввода.\n");

            while (getchar() != '\n');
            { 
                continue; 
            }
        }

        if (main_choice == 0)
        {
            break;
        }

        if (main_choice == 3 || main_choice == 4)
        {
            current_func = (main_choice == 3) ? Y : V;
            func_name = (main_choice == 3) ? "Y(x)" : "V(x)";

            printf("\nмассив для %s\n", func_name);
            for (int i = 0; i < 10; i++)
            {
                double xmin = 0.1 + 1.0 * (5.0 - 0.1) * rand() / RAND_MAX;
                double dx = 0.1 + 1.0 * (1.0 - 0.1) * rand() / RAND_MAX;
                double xmax = xmin + 2.0;

                double* x_arr;

                int count = generate_grid(xmin, xmax, dx, 1, &x_arr);

                if (count > 0)
                {
                    double* y_arr = tabl_func(current_func, x_arr, count);
                    sort_func(y_arr, count, 'a');

                    printf("набор %2d: ", i + 1);

                    for (int k = 0; k < count && k < 5; k++)
                    {
                        if (y_arr[k] == ERR_VAL)
                        {
                            printf("[ERR] ");
                        }

                        else
                        {
                            printf("%.6lf ", y_arr[k]);
                        }
                    }

                    printf("\n");
                    free(x_arr);
                    free(y_arr); // очищаем память после использования
                }
            }

            printf("\nслучайные точки:\n");

            for (int i = 0; i < 10; i++)
            {
                double x = 0.1 + 1.0 * (5.0 - 0.1) * rand() / RAND_MAX;
                double y = calc_safe(current_func, x);

                if (y == ERR_VAL)
                {
                    printf("  %6.3lf |     ОШИБКА\n", x);
                }

                else
                {
                    printf("   %6.3lf |     %s = %.6lf\n", x, func_name, y);
                }
            }

            continue;
        }

        if (main_choice == 5 || main_choice == 6)
        {
            current_func = (main_choice == 5) ? Y : V;
            func_name = (main_choice == 5) ? "Y(x)" : "V(x)";

            int pz3_action;
            double* current_arr = NULL;
            int current_size = 0;

            while (1)
            {
                printf("\n\n\n1. cчитать массив из файла\n");
                printf("2. рассчитать массив (сетка)\n");
                printf("3. показать текущий массив\n");
                printf("4. произведение элементов с нечетными номерами\n");
                printf("5. поиск значения\n");
                printf("6. записать текущий массив в файл\n");
                printf("0. Назад\n");
                printf("выберите действие: ");

                if (scanf("%d", &pz3_action) != 1)
                {
                    printf("ошибка ввода.\n");
                    while (getchar() != '\n');
                    continue;
                }

                if (pz3_action == 0)
                {
                    break;
                }

                if (pz3_action == 1)
                {
                    char filename[100];
                    printf("введите имя файла: ");
                    scanf("%s", filename);

                    FILE* f = fopen(filename, "r"); // "r" - открытие файла для чтения
                    if (f)
                    {
                        if (current_arr)
                        {
                            free(current_arr);
                        }

                        current_size = 0;
                        int capacity = 10;
                        current_arr = (double*)malloc(capacity * sizeof(double));
                        double temp;

                        while (fscanf(f, "%lf", &temp) == 1) // fscanf читает по одному числу, пока не дойдет до конца файла
                        {
                            if (current_size >= capacity)
                            {
                                capacity *= 2;
                                current_arr = (double*)realloc(current_arr, capacity * sizeof(double));
                            }

                            current_arr[current_size++] = temp;
                        }

                        fclose(f);
                        printf("считано %d элементов.\n", current_size);
                    }

                    else
                    {
                        printf("ошибка открытия файла!\n");
                    }
                }

                else if (pz3_action == 2)
                {
                    double start, end, step;
                    int type;

                    printf("введите начало интервала: ");
                    if (scanf("%lf", &start) != 1)
                    {
                        printf("ошибка ввода.\n");
                        while (getchar() != '\n');
                        continue;
                    }

                    printf("введите конец интервала: ");
                    if (scanf("%lf", &end) != 1)
                    {
                        printf("ошибка ввода.\n");
                        while (getchar() != '\n');
                        continue;
                    }

                    printf("введите шаг: ");
                    if (scanf("%lf", &step) != 1)
                    {
                        printf("ошибка ввода.\n");
                        while (getchar() != '\n');
                        continue;
                    }

                    printf("выберите тип интервала (1 = [a,b], 2 = (a,b), 3 = [a,b), 4 = (a,b]): ");
                    if (scanf("%d", &type) != 1)
                    {
                        printf("ошибка ввода.\n");
                        while (getchar() != '\n');
                        continue;
                    }

                    if (current_arr)
                    {
                        free(current_arr);
                    }

                    double* x_arr = NULL;
                    current_size = generate_grid(start, end, step, type, &x_arr);
                    if (current_size > 0)
                    {
                        current_arr = tabl_func(current_func, x_arr, current_size);
                        free(x_arr);

                        if (current_arr != NULL)
                        {
                            printf("количество элементов: %d\n", current_size);
                        }
                        else
                        {
                            printf("ошибка расчёта массива.\n");
                            current_size = 0;
                        }
                    }

                    else
                    {
                        if (x_arr) free(x_arr);
                        printf("не удалось создать сетку.\n");
                        current_size = 0;
                    }
                }

                else if (pz3_action == 3)
                {
                    if (current_arr && current_size > 0)
                    {
                        for (int i = 0; i < current_size; i++)
                        {
                            if (current_arr[i] == ERR_VAL)
                            {
                                printf("ошибка. ");
                            }

                            else
                            {
                                printf("%.6lf ", current_arr[i]);
                            }
                        }
                        printf("\n");
                    }

                    else
                    {
                        printf("массив пуст.\n");
                    }
                }

                else if (pz3_action == 4)
                {
                    if (current_arr && current_size > 0)
                    {
                        printf("произведение нечетных: %.9lf\n", calc_func(current_arr, current_size));
                    }

                    else
                    {
                        printf("массив пуст.\n");
                    }
                }

                else if (pz3_action == 5)
                {
                    if (current_arr && current_size > 0)
                    {
                        double target;
                        printf("введите значение для поиска: ");
                        if (scanf("%lf", &target) != 1)
                        {
                            printf("ошибка ввода.\n");
                            while (getchar() != '\n');
                            continue;
                        }
                        int idx = find_func(current_arr, target, current_size);
                        if (idx != -1) printf("индекс: %d\n", idx);
                        else printf("не найдено.\n");
                    }

                    else printf("массив пуст.\n");
                }

                else if (pz3_action == 6)
                {
                    if (current_arr && current_size > 0)
                    {
                        char filename[100];
                        printf("введите имя файла для записи: ");
                        scanf("%s", filename);
                        FILE* f = fopen(filename, "w"); // "w" - открывает файл и затирает его старое содержимое
                        if (f)
                        {
                            for (int i = 0; i < current_size; i++) fprintf(f, "%lf\n", current_arr[i]);
                            fclose(f);
                            printf("записано в файл %s\n", filename);
                        }

                        else printf("ошибка записи.\n");
                    }

                    else printf("массив пуст.\n");
                }
            }

            if (current_arr) free(current_arr);
            continue;
        }

        if (main_choice == 1 || main_choice == 2)
        {
            current_func = (main_choice == 1) ? Y : V;
            func_name = (main_choice == 1) ? "Y(x)" : "V(x)";

            int action;
            while (1)
            {
                printf("\n\n\n1. точка\n");
                printf("2. таблица\n");
                printf("3. график\n");
                printf("0. назад\n");
                printf("выберите действие: ");

                if (scanf("%d", &action) != 1)
                {
                    printf("ошибка ввода.\n");
                    while (getchar() != '\n');
                    continue;
                }

                if (action == 0)
                {
                    break;
                }

                if (action == 1)
                {
                    double x;
                    printf("введите x: ");
                    if (scanf("%lf", &x) != 1)
                    {
                        printf("ошибка ввода.\n");
                        while (getchar() != '\n');
                        continue;
                    }

                    double y = calc_safe(current_func, x);
                    if (y == ERR_VAL)
                    {
                        printf("x вне ОДЗ.\n");
                    }

                    else
                    {
                        printf("%s(%lf) = %lf\n", func_name, x, y);
                    }
                }

                else if (action == 2 || action == 3)
                {
                    double start, end, step;
                    int type;

                    printf("введите начало интервала: ");
                    if (scanf("%lf", &start) != 1)
                    {
                        printf("ошибка ввода.\n");
                        while (getchar() != '\n');
                        continue;
                    }

                    printf("введите конец интервала: ");
                    if (scanf("%lf", &end) != 1)
                    {
                        printf("ошибка ввода.\n");
                        while (getchar() != '\n');
                        continue;
                    }

                    printf("введите шаг: ");
                    if (scanf("%lf", &step) != 1)
                    {
                        printf("ошибка ввода.\n");
                        while (getchar() != '\n');
                        continue;
                    }

                    printf("введите тип интервала (1 = [a,b], 2 = (a,b), 3 = [a,b), 4 = (a,b]): ");
                    if (scanf("%d", &type) != 1)
                    {
                        printf("ошибка ввода.\n");
                        while (getchar() != '\n');
                        continue;
                    }

                    double* x_arr = NULL;
                    int count = generate_grid(start, end, step, type, &x_arr);

                    if (count > 0)
                    {
                        double* y_arr = tabl_func(current_func, x_arr, count);
                        if (y_arr != NULL)
                        {
                            if (action == 2)
                            {
                                printf("\n-------------------------------------------------\n");
                                printf("|       x       |            F(x)             |\n");
                                printf("-------------------------------------------------\n");
                                for (int i = 0; i < count; i++)
                                {
                                    if (y_arr[i] == ERR_VAL)
                                    {
                                        printf("| %13.4lf |    ОШИБКА           |\n", x_arr[i]);
                                    }

                                    else
                                    {
                                        printf("| %13.4lf | %23.9lf |\n", x_arr[i], y_arr[i]);
                                    }
                                }

                                printf("-------------------------------------------------\n");
                            }

                            else
                            {
                                double max_val = 1.0;
                                for (int i = 0; i < count; i++)
                                {
                                    if (y_arr[i] != ERR_VAL && fabs(y_arr[i]) > max_val)
                                    {
                                        max_val = fabs(y_arr[i]);
                                    }
                                }

                                int w = 25; // половина ширины графика

                                for (int i = 0; i < count; i++)
                                {
                                    printf("%6.2lf | ", x_arr[i]);
                                    if (y_arr[i] == ERR_VAL)
                                    {
                                        printf("ошибка\n");
                                        continue;
                                    }

                                    int stars = (int)(fabs(y_arr[i]) / max_val * w);
                                    if (stars > w)
                                    {
                                        stars = w;
                                    }

                                    if (y_arr[i] > 0)
                                    {
                                        for (int k = 0; k < w; k++)
                                        {
                                            printf(" "); // пробелы
                                        }

                                        printf("|"); // ось

                                        for (int k = 0; k < stars; k++)
                                        {
                                            printf("*");
                                        }
                                    }
                                    else if (y_arr[i] < 0)
                                    {
                                        for (int k = 0; k < w - stars; k++)
                                        {
                                            printf(" ");
                                        }

                                        for (int k = 0; k < stars; k++)
                                        {
                                            printf("*");
                                        }

                                        printf("|");
                                    }

                                    else
                                    {
                                        for (int k = 0; k < w; k++)
                                        {
                                            printf(" ");
                                        }

                                        printf("|");
                                    }

                                    printf("\n");
                                }
                            }
                            free(y_arr);
                        }
                        free(x_arr);
                    }

                    else
                    {
                        if (x_arr) free(x_arr);
                        printf("неверный интервал или шаг.\n");
                    }
                }
            }
        }
    }
    return 0;
}


double Y(double x)
{
    double den = tan(exp(cos(sqrt(x))));
    if (fabs(den) < 0.000001)
    {
        return ERR_VAL;
    }

    return (sin(x * x + 1.0 / x + cbrt(x)) / den) * 0.000001;
}

double V(double x)
{
    if (x < 0)
    {
        return (1.0 + 2.0 * x) / (1.0 + x * x);
    }
    else if (x >= 0 && x < 1)
    {
        return sin(x) * sin(x) * sqrt(1.0 + x);
    }

    else
    {
        return sin(x) * sin(x) * exp(0.2 * x);
    }
}

double calc_safe(FuncPtr func, double x)
{
    if (func == Y)
    {
        if (x <= 0)
        {
            return ERR_VAL; // корень и 1/x (x должен быть > 0)
        }

        double arg = exp(cos(sqrt(x)));

        if (fabs(cos(arg)) < 0.000001)
        {
            return ERR_VAL; // деление на 0 в тангенсе (косинус аргумента не должен быть 0)
        }

        if (fabs(tan(arg)) < 0.000001)
        {
            return ERR_VAL;
        }
    }

    else if (func == V)
    {
        if (x >= 1 && 0.2 * x > 700.0)
        {
            return ERR_VAL; // переполнение
        }
    }

    return func(x);
}

int generate_grid(double start, double end, double step, int int_type, double** x_arr)
{
    if (step <= 0 || start > end) // возвращает пустое значение, если шаг отрицателен или перепутаны границы
    {
        return 0;
    }

    int capacity = (int)((end - start) / step) + 2; // количество элементов (+2 для запаса)
    *x_arr = (double*)malloc(capacity * sizeof(double));

    if (*x_arr == NULL)
    {
        return 0; // проверка, что память выделилась
    }

    int count = 0;
    for (int i = 0; ; i++)
    {
        double x = start + i * step;
        if (x > end + EPS) break;

        // нужно ли печатать точку (для интервалов)
        int valid = 1;
        if (int_type == 2 && (x <= start + EPS || x >= end - EPS)) valid = 0;
        if (int_type == 3 && (x >= end - EPS)) valid = 0;
        if (int_type == 4 && (x <= start + EPS)) valid = 0;

        if (valid)
        {
            (*x_arr)[count++] = x;
        }
    }

    return count;
}

double* tabl_func(FuncPtr func, double* x_arr, int count)
{
    double* y_arr = (double*)malloc(count * sizeof(double));
    if (y_arr == NULL)
    {
        return NULL;
    }

    for (int i = 0; i < count; i++)
    {
        y_arr[i] = calc_safe(func, x_arr[i]);
    }

    return y_arr;
}


void sort_func(double* arr, int size, char c)
{
    for (int i = 0; i < size - 1; i++)
    {
        for (int j = 0; j < size - i - 1; j++)
        {
            int need = 0;
            if ((c == 'a' || c == 'A') && arr[j] > arr[j + 1])
            {
                need = 1; // по возрастанию
            }

            if ((c == 'd' || c == 'D') && arr[j] < arr[j + 1])
            {
                need = 1;  // по убыванию
            }

            if (need)
            {
                double t = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = t; // изменение позиции элементов массива
            }
        }
    }
}

double calc_func(double* arr, int size)
{
    double product = 1.0;
    int has = 0;
    for (int i = 0; i < size; i += 2) // i += 2 берет четные индексы (нечетные номера)
    {
        if (arr[i] != ERR_VAL)
        {
            product *= arr[i];
            has = 1;
        }
    }

    return has ? product : 0.0;
}

int find_func(double* arr, double target, int size)
{
    for (int i = 0; i < size; i++)
    {
        if (fabs(arr[i] - target) < 0.000001)
        {
            return i;
        }
    }

    return -1; // ничего не нашли
}