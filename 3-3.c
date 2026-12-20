#include <stdio.h>
#include <float.h>
#include <math.h>
#include <stdlib.h>

/*
- @brief запрашивает у пользователя шаг изменения аргумента
- @return значение шага h (h > 0)
*/
double input();

/*
- @brief вычисляет значение функции 3**x
- @param x - значение аргумента
- @return значение функции
*/
double Y(const double x);

/*
- @brief вычисляет рекуррентный коэффициент 
- @param x - значение аргумента
- @param i - индекс шага
- @return значение рекуррентного коэффициента
*/
double Coef(const double x, const int i);

/*
- @brief вычисляет сумму членов ряда 
- @param x - значение аргумента
- @param e - порог точности 
- @return сумма членов ряда с заданной точностью
*/
double sumE(const double x, const double e);

/*
- @brief точка входа в программу
- @return возвращает 0, если программа выполнена корректно
*/
int main(){
    const double a = 0.1;
    const double b = 1.0;
    const double h = input();
    const double e = 0.0001;

    printf(" x        y        S\n");
    for (double x = a; x <= b + DBL_EPSILON; x += h){
        printf("%.2lf   %.5lf  %.5lf\n", x, Y(x), sumE(x, e));
    }
    return 0;
}

double input() {
    printf("Enter step: ");
    double h = 0;
    
    if (scanf("%lf", &h) != 1 || h < DBL_EPSILON){
        fprintf(stderr, "Error\n");
        exit(1);
    }
    
    return h;
}

double Y(const double x){
    return pow(3.0, x);
}

double Coef(const double x, const int i){
    return (x * log(3.0)) / (i + 1.0);
}

double sumE(const double x, const double e){
    double a = 1.0;
    double result = 0;
    
    for (int i = 0; fabs(a) >= e; i++){
        result += a;
        a *= Coef(x, i);
    }
    
    return result;
}
