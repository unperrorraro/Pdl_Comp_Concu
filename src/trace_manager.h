#ifndef TRACE_MANAGER_H
#define TRACE_MANAGER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Inicializar sistema de trazas
void init_trace_system(const char *filename);

// Registrar una producción aplicada
void trace_production(int prod_number);

// Finalizar sistema de trazas
void close_trace_system();

// Función auxiliar para obtener número de producción
int get_production_number(const char *production_name);

const char *get_production_string(int production_number);

#endif
