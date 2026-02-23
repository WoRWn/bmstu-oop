#include <iostream>
#include "errors.h"

using namespace std;

void print_errors(exit_t exit_code)
{
    switch (exit_code)
    {   
        case INVALID_APP_ARGS:
            cout << "Ошибка: некорректные аргументы приложения." << endl;
            break;
        case DIV_BY_ZERO:
            cout << "Ошибка: деление на ноль." << endl;
            break;
        case INVALID_FILE:
            cout << "Ошибка: некорректный файл." << endl;
            break;
        case INVALID_FILE_DATA:
            cout << "Ошибка: некорректные данные в файле." << endl;
            break;
        case ALLOC_ERR:
            cout << "Ошибка выделения памяти." << endl;
            break;
        case INVALID_ARGS:
            cout << "Ошибка: некорректные аргументы функции." << endl;
            break;
        case APP_INIT_FAILED:
            cout << "Ошибка инициализации приложения." << endl;
            break;
        case INVALID_ACTION:
            cout << "Ошибка: некорректное действие." << endl;
            break;
        default:
            cout << "Ошибка: Неизвестная ошибка." << endl;
            break;
    };
}