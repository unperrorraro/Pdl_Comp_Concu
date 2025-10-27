# Guía de Pruebas del Analizador Léxico

## Archivos de Prueba

### Casos Exitosos (OK)

1. **test_ok_simple.txt**
   - Programa mínimo con declaraciones básicas
   - Variables int y float, asignaciones simples

2. **test_ok_completo.txt**
   - Programa completo con todas las características
   - Funciones, variables, operadores, estructuras de control
   - Comentarios, números, strings, identificadores

3. **test_ok_strings.txt**
   - Prueba exhaustiva de cadenas de texto
   - Cadenas vacías, con espacios, con números

4. **test_ok_comentarios.txt**
   - Comentarios simples y multilínea
   - Comentarios con caracteres especiales

5. **test_ok_operadores.txt**
   - Todos los operadores: +, ++, =, ==, !=, !
   - Paréntesis, llaves, comas, punto y coma

6. **test_ok_numeros.txt**
   - Enteros: 0, 123, 999999999
   - Decimales: 0.0, 3.14159, 123.456

7. **test_ok_identificadores.txt**
   - Identificadores que empiezan con letra o _
   - Con números, camelCase, snake_case, etc.

### Casos de Error (ERR)

1. **test_err_float_malformed.txt**
   - Error: `ERR_FLOAT_MALFORMED`
   - Ejemplo: `123.` (falta dígitos después del punto)

2. **test_err_int_malformed.txt**
   - Error: `ERR_INT_MALFORMED`
   - Ejemplo: `123abc` (caracteres no válidos en entero)

3. **test_err_identifier_invalid.txt**
   - Error: `ERR_IDENTIFIER_INVALID`
   - Ejemplo: `var@iable` (carácter @ no permitido)

4. **test_err_unknown_token.txt**
   - Error: `ERR_UNKNOWN_TOKEN`
   - Ejemplo: `#` o `$` (caracteres no reconocidos)

5. **test_err_string_unclosed.txt**
   - Error: `ERR_STRING_UNCLOSED`
   - Ejemplo: `'Hola mundo` (falta comilla de cierre)

6. **test_err_comment_unclosed.txt**
   - Error: `ERR_COMMENT_UNCLOSED`
   - Ejemplo: `/* comentario sin cerrar`

7. **test_err_char_invalid.txt**
   - Error: `ERR_CHAR_INVALID`
   - Ejemplo: `$` (carácter no válido)

8. **test_err_multiple.txt**
   - Múltiples errores en un archivo
   - Verifica que se detiene en el primero

## Cómo Ejecutar las Pruebas

### Opción 1: Script Automático (Linux/Mac)

```bash
# Dar permisos de ejecución
chmod +x run_tests.sh

# Ejecutar todas las pruebas
./run_tests.sh
```

### Opción 2: Compilación y Ejecución Manual

```bash
# Compilar
gcc -o analizador tabla.c estados.c error_manager.c token.c -lm

# Ejecutar pruebas exitosas
./analizador test_ok_simple.txt salida.txt
./analizador test_ok_completo.txt salida.txt
./analizador test_ok_strings.txt salida.txt
# ... etc.

# Ejecutar pruebas con errores (deben terminar con exit code != 0)
./analizador test_err_float_malformed.txt salida.txt
./analizador test_err_int_malformed.txt salida.txt
# ... etc.
```

### Opción 3: Makefile (si existe)

```bash
make test
```

## Resultados Esperados

### Para archivos OK:
- **Exit code:** 0 (éxito)
- **Salida:** Tokens reconocidos correctamente
- **Archivo de salida:** Tabla de símbolos generada

### Para archivos ERR:
- **Exit code:** 1 (error)
- **Salida stderr:** Mensaje de error descriptivo con:
  - Número de línea donde ocurrió el error
  - Tipo de error
  - Lexema que causó el error
- **Ejemplo:**
  ```
  ERROR (Línea 3): Número decimal mal formado: debe tener dígitos después del punto decimal - '123.'
  ```

## Verificación de Errores

Cada archivo de error debe producir una salida específica:

| Archivo | Error Esperado |
|---------|----------------|
| `test_err_float_malformed.txt` | "Número decimal mal formado" |
| `test_err_int_malformed.txt` | "Número entero contiene caracteres no válidos" |
| `test_err_identifier_invalid.txt` | "Token no reconocido" |
| `test_err_unknown_token.txt` | "Token no reconocido" |
| `test_err_string_unclosed.txt` | "Cadena no cerrada" |
| `test_err_comment_unclosed.txt` | "Comentario no cerrado" |
| `test_err_char_invalid.txt` | "Token no reconocido" |

## Estructura del Proyecto

```
.
├── analizador              # Ejecutable compilado
├── estados.c               # Autómata léxico
├── estados.h
├── error_manager.c         # Manejo de errores
├── error_manager.h
├── tabla.c                 # Tabla de símbolos
├── tabla.h
├── token.c                 # Definiciones de tokens
├── token.h
├── test_ok_*.txt          # Casos de prueba exitosos
├── test_err_*.txt         # Casos de prueba con errores
├── run_tests.sh           # Script de pruebas automatizado
├── README_TESTS.md        # Esta guía
└── resultados/            # Directorio creado al ejecutar pruebas
    ├── log_*.txt          # Logs de ejecución
    └── out_*.txt          # Archivos de salida
```

## Notas Importantes

1. El programa se **detiene inmediatamente** al encontrar el primer error léxico
2. Los números de línea en los mensajes de error son precisos
3. El manejo de errores usa `exit(EXIT_FAILURE)`, por lo que no continúa después de un error
4. Todos los errores se reportan a **stderr**, no a stdout

## Añadir Nuevas Pruebas

Para añadir una nueva prueba:

1. Crear archivo `test_[tipo]_[nombre].txt`
2. Añadir al script `run_tests.sh` o ejecutar manualmente
3. Verificar el exit code y mensaje de error/éxito
