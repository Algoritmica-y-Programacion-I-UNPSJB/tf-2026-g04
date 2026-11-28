# Trabajo Integrador Final 2026 — Grupo 04

**Juego aprobado:** Buscaminas  
**Interfaz / Modalidad:** Consola — SDL3 optativo — 1 jugador  

## Integrantes y aportes
- Daniel Agustín Herrera (@Agusprogyeshua)
- Santiago Arranz (@SantiagoArranz)

## Reglas y alcance
La propuesta contempla un menú principal con las opciones jugar, ver ranking, consultar las reglas y salir.

Al iniciar una partida se solicitará un nombre o apodo y se permitirá seleccionar dificultad Normal o Difícil. El ranking y las estadísticas de partidas anteriores se guardarán en un archivo.

La interfaz prioritaria será por consola. Si el tiempo lo permite, el grupo podrá incorporar posteriormente una interfaz gráfica mediante SDL3 manteniendo separada la lógica del juego de la presentación.

## Compilación y ejecución
Para compilar ingresar: gcc -Wall -Wextra -std=c99 -o Buscaminas Buscaminas.c
Luego para ejecutar ./Buscaminas<!-- Completar con los comandos de compilación y ejecución y las dependencias necesarias -->

## Organización de datos y funciones
Bucaminas.c: Programa principal.
interfaz.h - juego.h - ranking.h: Funciones aparte que complementan al programa principal.<!-- Completar describiendo las estructuras, datos principales, funciones y flujo general del programa -->

## Interfaz gráfica
Consola.<!-- Completar solamente si finalmente se implementa la interfaz opcional con SDL3 -->
