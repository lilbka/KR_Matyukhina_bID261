#define _CRT_SECURE_NO_WARNINGS
#define _USE_MATH_DEFINES 
#include <locale.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define ERR_VAL -999999.0 // код ошибки для ОДЗ

double Y(double x);
double V(double x);

typedef double (*FuncPtr)(double); // указатель на функцию

double calc_safe(FuncPtr func, double x);
void print_table(FuncPtr func, double start, double end, double step, int interval_type);
void print_graph(FuncPtr func, double start, double end, double step, int interval_type);
int node_valid(int i, int n, int interval_type); // нужно ли печатать точку (для интервалов)

#define XMIN_TAB 0.1      // нижняя граница для xmin
#define XMAX_TAB 5.0      // верхняя граница для xmin
#define DX_MIN 0.1        // минимальный шаг
#define DX_MAX 1.0        // максимальный шаг
#define XMIN_VAL 0.1      // нижняя граница для случайных точек
#define XMAX_VAL 5.0      // верхняя граница для случайных точек
#define N_RANDOM 10       // количество случайных точек
#define NUM_ARRAYS 10     // количество наборов аргументов

double* tabl_func(FuncPtr func, double xmin, double xmax, double dx, int* size);
void sort_func(double* x, int size, char c);
void run_2(FuncPtr func, const char* func_name);

double calc_func(double* x, int size);
int find_func(double* x, double y, int size);
void run_3(FuncPtr func, const char* func_name);


int main()
{
    setlocale(LC_ALL, "RUS");

    // для подазадачи 2, вариант 18

    int stime;
    long ltime;
    ltime = time(NULL);
    stime = (unsigned)ltime / 2;
    srand(stime);

    // подзадача 1, вариант 18

    int main_choice;
    FuncPtr current_func = NULL;
    const char* func_name = "";

    while (1)
    {
        printf("\n\n1. выбрать функцию Y(x)\n");
        printf("2. выбрать функцию V(x)\n");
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
            continue;
        }

        if (main_choice == 0)
        {
            break;
        }

        if (main_choice == 3)
        {
            run_2(Y, "Y(x)");
            continue;

        }

        if (main_choice == 4)
        {
            run_2(V, "V(x)");
            continue;
        }

        if (main_choice == 5) 
        { 
            run_3(Y, "Y(x)"); 
            continue;
        }

        if (main_choice == 6) 
        { 
            run_3(V, "V(x)");
            continue;
        }

        if (main_choice == 1) 
        {
            current_func = Y; 
            func_name = "Y(x)"; 
        }

        else if (main_choice == 2) 
        { 
            current_func = V;
            func_name = "V(x)"; 
        }

        else 
        { 
            printf("неверный выбор.\n"); 
            continue; 
        }

        int action;

        while (1)
        {
            printf("\n\n1. вычислить в одной точке\n");
            printf("2. вывести таблицу\n");
            printf("3. вывести график\n");
            printf("0. назад\n");
            printf("выберите действие: ");
            scanf("%d", &action);

            if (action == 0)
            {
                break;
            }

            if (action == 1)
            {
                double x, y;

                printf("введите x: ");
                scanf("%lf", &x);

                y = calc_safe(current_func, x);
                if (y == ERR_VAL)
                {
                    printf("x вне области допустимых значений.\n");
                }

                else
                {
                    printf("%s(%lf) = %lf\n", func_name, x, y);
                }
            }

            else if (action == 2 || action == 3) 
            {
                double start, end, step;
                int int_type;

                printf("введите начало интервала: ");
                scanf("%lf", &start);
                printf("введите конец интервала: ");
                scanf("%lf", &end);
                printf("введите шаг: ");
                scanf("%lf", &step);

                if (step <= 0 || start >= end) 
                {
                    printf("шаг > 0, начало < конца.\n");
                    continue;
                }

                printf("1. отрезок [a, b]\n");
                printf("2. интервал (a, b)\n");
                printf("3. полуинтервал [a, b)\n");
                printf("4. полуинтервал (a, b]\n");
                printf("выберите тип интервала: ");
                scanf("%d", &int_type);

                if (action == 2)
                {
                    print_table(current_func, start, end, step, int_type);
                }

                else
                {
                    print_graph(current_func, start, end, step, int_type);
                }
            }

            else 
            {
                printf("неверный выбор.\n");
            }
        }
    }

    // подзадача 3, вариант 18

    return 0;
}

double Y(double x)
{
    double den = tan(exp(cos(sqrt(x))));
    double numer = sin(x * x + 1.0 / x + cbrt(x));
    return (numer / den) * 0.000001;
}

double V(double x)
{
    if (x < 0) 
    {
        return (1.0 + 2.0 * x) / (1.0 + x * x);
    }

    else if (x >= 0 && x < 1) 
    {
        double sin_sq = sin(x) * sin(x);
        return sin_sq * sqrt(1.0 + x);
    }

    else 
    {
        double sin_sq = sin(x) * sin(x);
        return sin_sq * exp(0.2 * x);
    }
}

double calc_safe(FuncPtr func, double x) 
{
    if (func == Y) 
    {
        if (x <= 0)
        {
            return ERR_VAL; // корень и 1/x
        }

        double arg = exp(cos(sqrt(x)));

        if (fabs(cos(arg)) < 0.000001)
        {
            return ERR_VAL; // деление на 0 в тангенсе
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

int node_valid(int i, int n, int interval_type) 
{
    if (interval_type == 1)
    {
        return 1;
    }  

    if (interval_type == 2)
    {
        return (i > 0 && i < n);
    }

    if (interval_type == 3)
    {
        return (i < n);
    }

    if (interval_type == 4)
    {
        return (i > 0);
    }

    return 1;
}

void print_table(FuncPtr func, double start, double end, double step, int interval_type)
{
    int n = (int)floor((end - start) / step + 0.000001); // приведение к int

    printf("\n-------------------------------------------------\n");
    printf("|       x       |            F(x)        |\n");
    printf("-------------------------------------------------\n");

    for (int i = 0; i <= n; i++) 
    {
        if (!node_valid(i, n, interval_type))
        {
            continue;
        }

        double x = start + i * step;
        double y = calc_safe(func, x);

        if (y == ERR_VAL)
        {
            printf("| %13.4lf |         ОШИБКА          |\n", x);
        }

        else
        {
            printf("| %13.4lf | %23.9lf |\n", x, y);
        }
    }

    printf("-------------------------------------------------\n\n");
}

void print_graph(FuncPtr func, double start, double end, double step, int interval_type) 
{
    int n = (int)round((end - start) / step);
    double max_val = 0.0;

    for (int i = 0; i <= n; i++) 
    {
        if (!node_valid(i, n, interval_type))
        {
            continue;
        }

        double x = start + i * step;
        double y = calc_safe(func, x);

        if (y != ERR_VAL && fabs(y) > max_val)
        {
            max_val = fabs(y);
        }
    }

    if (max_val == 0.0)
    {
        max_val = 1.0;
    }

    int half_width = 25;

    for (int i = 0; i <= n; i++)
    {
        if (!node_valid(i, n, interval_type))
        {
            continue;
        }

        double x = start + i * step;
        double y = calc_safe(func, x);

        printf("%6.2lf | ", x);
        if (y == ERR_VAL) 
        { 
            printf("ошибка\n");
            continue; 
        }

        int stars = (int)(fabs(y) / max_val * half_width);
        if (stars > half_width) stars = half_width;

        if (y > 0)
        {
            for (int k = 0; k < half_width; k++)
            {
                printf(" ");
            }

            printf("|");

            for (int k = 0; k < stars; k++)
            {
                printf("*");
            }
        }

        else if (y < 0)
        {
            for (int k = 0; k < half_width - stars; k++)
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
            for (int k = 0; k < half_width; k++)
            {
                printf(" ");
            }

            printf("|");
        }

        printf("\n");
    }
}

double* tabl_func(FuncPtr func, double xmin, double xmax, double dx, int* size) 
{
    if (dx <= 0 || xmin >= xmax)
    {
        return NULL; // возвращает пустое значение, если шаг отрицателен или перепутаны границы
    }

    int n = (int)floor((xmax - xmin) / dx + 0.000001) + 1; // количество элементоа

    double* arr = (double*)malloc(n * sizeof(double));

    if (arr == NULL) // проверка, что память выделилась
    {
        return NULL;
    }

    for (int i = 0; i < n; i++) {
        double x = xmin + i * dx;
        arr[i] = calc_safe(func, x);
    }

    *size = n;

    return arr;
}

void sort_func(double* x, int size, char c) 
{
    for (int i = 0; i < size - 1; i++) 
    {
        for (int j = 0; j < size - i - 1; j++)
        {
            int need_swap = 0;

            if ((c == 'a' || c == 'A') && x[j] > x[j + 1])
            {
                need_swap = 1; // по возрастанию 
            }

            if ((c == 'd' || c == 'D') && x[j] < x[j + 1])
            {
                need_swap = 1; // по убыванию
            }

            if (need_swap) // изменение позиции элементов массива 
            {
                double temp = x[j];
                x[j] = x[j + 1];
                x[j + 1] = temp;
            }
        }
    }
}

void run_2(FuncPtr func, const char* func_name)
{
    printf("\nгенерация %d (xmin и dx):\n", NUM_ARRAYS);
    
    for (int i = 0; i < NUM_ARRAYS; i++) 
    {
        double xmin = XMIN_TAB + 1.0 * (XMAX_TAB - XMIN_TAB) * rand() / RAND_MAX;
        double dx = DX_MIN + 1.0 * (DX_MAX - DX_MIN) * rand() / RAND_MAX;

        double xmax = xmin + 2.0;

        int size;
        double* arr = tabl_func(func, xmin, xmax, dx, &size);

        if (arr != NULL)
        {
            sort_func(arr, size, 'a'); // сортировка по возрастанию

            printf("\nнабор %2d: xmin=%.3lf, xmax=%.3lf, dx=%.3lf\n", i + 1, xmin, xmax, dx);
            printf("  массив из %d эл:\n  ", size);

            for (int k = 0; k < size && k < 5; k++) 
            {
                if (arr[k] == ERR_VAL)
                {
                    printf("[ERR] ");
                }

                else
                {
                    printf("%.7lf ", arr[k]);
                }
            }

            for (int k = (size > 5 ? size - 5 : 0); k < size; k++)
            {
                if (arr[k] == ERR_VAL)
                {
                    printf("[ERR] ");
                }

                else
                {
                    printf("%.7lf ", arr[k]);
                }
            }

            printf("\n");

            free(arr);
        }
    }

    for (int i = 0; i < N_RANDOM; i++) 
    {
        double x = XMIN_VAL + 1.0 * (XMAX_VAL - XMIN_VAL) * rand() / RAND_MAX;

        double y = calc_safe(func, x);

        if (y == ERR_VAL)
        {
            printf("x = %7.4lf | %s = ОШИБКА (вне ОДЗ)\n", x, func_name);
        }

        else
        {
            printf("x = %7.4lf | %s = %.6lf\n", x, func_name, y);
        }
    }

    printf("\n");
}

// для подазадачи 3, вариант 18

double calc_func(double* x, int size) 
{
    if (size < 2)
    {
        return 0.0;
    }

    double product = 1.0;
    int has_elements = 0;

    for (int i = 1; i < size; i += 2) 
    { 
        if (x[i] != ERR_VAL)
        {
            product *= x[i];
            has_elements = 1;
        }
    }

    return has_elements ? product : 0.0;
}

int find_func(double* x, double y, int size) 
{
    for (int i = 0; i < size; i++)
    {
        if (fabs(x[i] - y) < 0.000001) 
        {
            return i;
        }
    }
    return -1;
}

void run_3(FuncPtr func, const char* func_name) 
{
    int size;
    double xmin = 1.0, xmax = 5.0, dx = 0.5;
    double* arr = tabl_func(func, xmin, xmax, dx, &size);

    if (arr == NULL)
    {
        printf("не удалось создать массив.\n");
        return;
    }

    double prod = calc_func(arr, size);
    printf("\nпроизведение элементов с нечетными номерами:\n");
    printf("ответ: %.9lf\n", prod);

    printf("\nпоиск значения в массиве:\n");
    printf("введите значение, которое хотите найти: ", arr[1]);

    double target;
    scanf("%lf", &target);

    int idx = find_func(arr, target, size);

    if (idx != -1)
    {
        printf("значение: %d\n", idx);
    }

    else
    {
        printf("значение не найдено в массиве.\n");
    }

    const char* filepath = "2.txt"; // файл будет в папках проекта

    FILE* f_out = fopen(filepath, "w"); // w - открывает файл и его содержимое

    if (f_out != NULL) 
    {
        for (int i = 0; i < size; i++)
        {
            fprintf(f_out, "%lf\n", arr[i]);
        }

        fclose(f_out);

        printf("\nмассив успешно записан в файл:\n   %s\n", filepath);
    }
    else
    {
        printf("\nошибка открытия файла для записи!\n");
    }

    printf("\nчтение массива из файла:\n");

    FILE* f_in = fopen(filepath, "r"); // r - чтение
    if (f_in != NULL) 
    {
        double temp;
        while (fscanf(f_in, "%lf", &temp) != EOF)
        {
            printf("%.3lf ", temp);
        }

        printf("\n");
        fclose(f_in);
    }
    else
    {
        printf("ошибка открытия файла для чтения!\n");
    }

    free(arr);
}
