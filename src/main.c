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

/** @file main.c
 ** @brief programa principal para probar la calculadora abstracta.
 ** @author Alarcon Rocio.
 **/

/* === Headers files inclusions ================================================================ */

#include "calculadora.h"
#include <stdio.h>

/* === Macros definitions ====================================================================== */

/* === Private data type declarations ========================================================== */

/* === Private function declarations =========================================================== */

/**
 * @brief Operacion que implementa la suma.
 * @param a Primer operando.
 * @param b Segundo operando.
 * @return Resultado de la suma.
 */
static int OperationAdd(int a, int b);

/**
 * @brief Operacion que implementa la resta.
 * @param a Primer operando.
 * @param b Segundo operando.
 * @return Resultado de la resta.
 */
static int OperationSubtract(int a, int b);

/**
 * @brief Funcion que implementa la multiplicacion.
 * @param a Primer operando.
 * @param b Segundo operando.
 * @return el resultado de a * b.
 */
static int OperationMultiply(int a, int b);

/**
 * @brief Funcion que implementa la division.
 * @param a Primer operando.
 * @param b Segundo operando.
 * @return el resultado de a / b devuelve 0 si hay division por cero).
 */
static int OperationDivide(int a, int b);


/* === Private variable definitions ============================================================ */

/* === Public variable definition  ============================================================= */

/* === Private function definitions ============================================================ */

static int OperationAdd(int a, int b) {
    return a + b;
}

static int OperationSubtract(int a, int b) {
    return a - b;
}
static int OperationMultiply(int a, int b) {
    return a * b;
}

static int OperationDivide(int a, int b) {
    if (b == 0)
    {
        return 0;
    }
    
    return a / b;
}


/* === Public function implementation ========================================================== */

int main(void) {
    static const char suma[] = "12+23";
    static const char resta[] = "23-12";
    static const char producto[] = "2*4";
    static const char division[] = "10/2";

    calculator_t calculadora = CalculatorCreate();

    CalculatorAddOperation(calculadora, '+', OperationAdd);
    CalculatorAddOperation(calculadora, '-', OperationSubtract);
    CalculatorAddOperation(calculadora, '*', OperationMultiply);
    CalculatorAddOperation(calculadora, '/', OperationDivide);

    printf("Prueba de la calculadora abstracta...\n");
    printf("%s = %i\n", suma, CalculatorCalculate(calculadora, suma));
    printf("%s = %i\n", resta, CalculatorCalculate(calculadora, resta));
    printf("%s = %i\n", producto, CalculatorCalculate(calculadora, producto));
    printf("%s = %i\n", division, CalculatorCalculate(calculadora, division));

    return 0;
}

/* === End of documentation ==================================================================== */