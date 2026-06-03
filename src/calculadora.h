/*********************************************************************************************************************
Copyright 2016-2025, Laboratorio de Microprocesadores
Facultad de Ciencias Exactas y Tecnologia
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

#ifndef CALCULADORA_H_
#define CALCULADORA_H_

/** @file calculadora.h
 ** @brief Definiciones e interfaz de la calculadora abstracta usando el patrón estrategia.
 ** @author Alarcon Rocio.
 **/

/* === Headers files inclusions ==================================================================================== */

#include <stdbool.h>

/* === Header for C++ compatibility ================================================================================ */

#ifdef __cplusplus
extern "C" {
#endif

/* === Public macros definitions =================================================================================== */

/* === Public data type declarations =============================================================================== */
/**
 * @brief Tipo de dato que presenta el puntero al objeto calculadora.
 */
typedef struct calculator_s * calculator_t;

/**
 * @brief Interfaz para las operaciones matematicas (patron Estrategia).
 * * Define la firma que deben cumplir todas las funciones que se agreguen.
 * @param a Primer operando.
 * @param b Segundo operando.
 * @return El resultado de aplicar la operacion entre a y b.
 */
typedef int (*operation_func_t)(int a, int b);

/* === Public variable declarations ================================================================================ */

/* === Public function declarations ================================================================================ */

/**
 * @brief Crea una nueva instancia de una calculadora abstracta.
 * @return Puntero al objeto calculadora creado, o NULL si no hay memoria disponible.
 */
calculator_t CalculatorCreate(void);

/**
 * @brief "Enseña" a la calculadora una nueva operacion vinculando un simbolo a una funcion.
 * @param calc Puntero al objeto calculadora.
 * @param operador Simbolo que representa la operacion.
 * @param funcion Puntero a la funcion que implementa la operacion matematica.
 * @return true si la operacion se agrego correctamente, false en caso de error.
 */
bool CalculatorAddOperation(calculator_t calc, char operador, operation_func_t funcion);

/**
 * @brief Evalua una expresion matematica buscando la funcion correpondiente al operador.
 * @param calc Puntero al objeto calculadora que contiene las operaciones conocidas.
 * @param expresion Cadena de texto con la operacion a realizar.
 * @return El resultado entero de la operacion.
 */
int CalculatorCalculate(calculator_t calc, const char * expresion);

/**
 * @brief Operacion que implementa la suma.
 * @param a Primer operando.
 * @param b Segundo operando.
 * @return Resultado de la suma.
 */
int OperationAdd(int a, int b);

/**
 * @brief Operacion que implementa la resta.
 * @param a Primer operando.
 * @param b Segundo operando.
 * @return Resultado de la resta.
 */
int OperationSubtract(int a, int b);

/**
 * @brief Funcion que implementa la multiplicacion.
 * @param a Primer operando.
 * @param b Segundo operando.
 * @return el resultado de a * b.
 */
int OperationMultiply(int a, int b);

/**
 * @brief Funcion que implementa la division.
 * @param a Primer operando.
 * @param b Segundo operando.
 * @return el resultado de a / b devuelve 0 si hay division por cero).
 */
int OperationDivide(int a, int b);

/* === End of conditional blocks =================================================================================== */

#ifdef __cplusplus
}
#endif

#endif /* CALCULADORA_H_ */