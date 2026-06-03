/*********************************************************************************************************************
Copyright 2016-2025, Laboratorio de Microprocesadores
Facultad de Ciencias Exactas y Tecnología
Universidad Nacional de Tucuman
http://www.microprocesadores.unt.edu.ar/

Copyright 2026, Alarcon Fajardo Rocio Belen <rocialarcon555@gmail.com>

Permission is hereby granted, free of charge, to any person obtaining a copy of
this software and associated documentation files (the "Software"), to deal in
the Software without restriction, including without limitation the rights to
use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
the Software, and to permit persons to whom the Software is furnished to do so,
subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

SPDX-License-Identifier: MIT
*************************************************************************************************/

/** @file calculadora.c
 ** @brief Implementacion de la calculadora abstracta usando listas enlazadas.
 ** @author Alarcon Rocio.
 **/

/* === Headers files inclusions ================================================================ */

#include "calculadora.h"
#include <stdlib.h>


/* === Macros definitions ====================================================================== */

/* === Private data type declarations ========================================================== */
/**
 * @brief Puntero al nodo de una operacion de la calculadora.
 */
typedef struct operation_s * operation_t;

/**
 * @brief Estructura de un nodo para la lista simplemente enlazada de operaciones.
 */
struct operation_s {
    char operador;
    operation_func_t funcion;
    operation_t next; 
};

/**
 * @brief Estructura del objeto calculadora.
 */
struct calculator_s {
    operation_t operacion;
};

/* === Private function declarations =========================================================== */

/**
 * @brief Busca una operacion en la lista enlazada a partir de su simbolo.
 * @param calc Puntero a la calculadora.
 * @param operador Simbolo a buscar.
 * @return Puntero al nodo de la operacion si la encuentra, o NULL si no existe.
 */
static operation_t FindOperation(calculator_t calc, char operador);


/* === Private variable definitions ============================================================ */

/* === Public variable definition  ============================================================= */

/* === Private function definitions ============================================================ */

static operation_t FindOperation(calculator_t calc, char operador) {
    operation_t current = calc->operacion;
    while (current != NULL)
    {
        if (current->operador == operador)
        {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

/* === Public function implementation ========================================================== */

calculator_t CalculatorCreate(void) {
    calculator_t calc = malloc(sizeof(struct calculator_s));
    if (calc != NULL)
    {
        calc->operacion = NULL;
    }
    return calc;
}

bool CalculatorAddOperation(calculator_t calc, char operador, operation_func_t funcion) {
    if (calc == NULL || funcion == NULL) 
    {
        return false;
    }

    if (FindOperation(calc, operador) != NULL)
    {
        return false;
    }
    
    operation_t new_op = malloc(sizeof(struct operation_s));
    if (new_op == NULL)
    {
        return false;
    }

    new_op->operador = operador;
    new_op->funcion = funcion;
    new_op->next = calc->operacion;
    calc->operacion = new_op;
    return true;
   
}

int CalculatorCalculate(calculator_t calc, const char * expresion) {
    int a = 0;
    int b = 0;
    char operador = 0;
    int i = 0;

    if (calc == NULL || expresion == NULL)
    {
        return 0;
    }
    
    while (expresion[i] >= '0' && expresion[i] <= '9')
    {
        a = a * 10 + (expresion[i] - '0');
        i++;
    }
    operador = expresion[i];
    i++;
    while (expresion[i] >= '0' && expresion[i] <= '9')
    {
        b = b * 10 + (expresion[i] - '0');
        i++;
    }
    operation_t op= FindOperation(calc, operador);
    if (op != NULL)
    {
        return op->funcion(a,b);
    }
    return 0;
}

int OperationAdd(int a, int b) {
    return a + b;
}

int OperationSubtract(int a, int b) {
    return a - b;
}
int OperationMultiply(int a, int b) {
    return a * b;
}

int OperationDivide(int a, int b) {
    if (b == 0)
    {
        return 0;
    }
    
    return a / b;
}


/* === End of documentation ==================================================================== */