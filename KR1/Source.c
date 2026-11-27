#define _CRT_SECURE_NO_WARNINGS
#define _USE_MATH_DEFINES 
#include <locale.h>
#include <stdio.h>
#include <math.h>

#define ERR_VAL -999999.0 // код ошибки для ОДЗ

double Y(double x);
double V(double x);

typedef double (*FuncPtr)(double); // указатель на функцию

double calc_safe(FuncPtr func, double x);
void print_table(FuncPtr func, double start, double end, double step, int interval_type);
void print_graph(FuncPtr func, double start, double end, double step, int interval_type);
int node_valid(int i, int n, int interval_type); // нужно ли печатать точку (для интервалов)

int main()
{
    setlocale(LC_ALL, "RUS");

    // подзадача 1, вариант 18

    int main_choice;
    FuncPtr current_func = NULL;
    const char* func_name = "";

    while (1)
    {
        printf("\n\n1. выбрать функцию Y(x)\n");
        printf("2. выбрать функцию V(x)\n");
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
                    printf("Ошибка: x вне области допустимых значений.\n");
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