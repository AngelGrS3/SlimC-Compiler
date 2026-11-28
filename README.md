# SlimC Compiler

## Descripción

SlimC es un mini compilador desarrollado utilizando Flex y Bison. Implementa análisis léxico, sintáctico y semántico para un subconjunto del lenguaje C requerido para la materia de Compiladores.

## Tecnologias

- C
- Flex
- Bison
- GCC
- GNU Make

## Requisitos

En Debian/Ubuntu:

```bash
sudo apt update
sudo apt install flex bison gcc make libfl-dev
```

## Estructura del proyecto

- `src/lexer.l`: especificación del analizador léxico.
- `src/parser.y`: especificación del analizador sintáctico y reglas semánticas.
- `tests/`: programas de prueba.
- `build/`: archivos generados durante la compilación.
- `Makefile`: automatización de la compilación.

## Compilación

```bash
make
```

## Ejecución

```bash
./build/mini_compilador tests/prueba.c
```

## Limpieza

```bash
make clean
```
