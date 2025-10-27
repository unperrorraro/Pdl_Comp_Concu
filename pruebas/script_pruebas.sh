#!/bin/bash

# Script para ejecutar todas las pruebas del analizador léxico

# Colores para output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# Compilar el programa
echo -e "${YELLOW}Compilando el programa...${NC}"
gcc -o analizador ../tabla.c ../estados.c ../error_manager.c ../token.c -lm

if [ $? -ne 0 ]; then
    echo -e "${RED}Error al compilar${NC}"
    exit 1
fi

echo -e "${GREEN}Compilación exitosa${NC}\n"

# Crear directorio para resultados
mkdir -p resultados

echo "=========================================="
echo "PRUEBAS CON CASOS EXITOSOS"
echo "=========================================="

# Test 1: Programa simple
echo -e "\n${YELLOW}Test 1: Programa simple${NC}"
./analizador test_ok_simple.txt  > resultados/log_simple.txt 2>&1
if [ $? -eq 0 ]; then
    echo -e "${GREEN}✓ Pasó correctamente${NC}"
else
    echo -e "${RED}✗ Falló inesperadamente${NC}"
fi

# Test 2: Programa completo
echo -e "\n${YELLOW}Test 2: Programa completo${NC}"
./analizador test_ok_completo.txt  > resultados/log_completo.txt 2>&1
if [ $? -eq 0 ]; then
    echo -e "${GREEN}✓ Pasó correctamente${NC}"
else
    echo -e "${RED}✗ Falló inesperadamente${NC}"
fi

# Test 3: Strings
echo -e "\n${YELLOW}Test 3: Prueba de strings${NC}"
./analizador test_ok_strings.txt > resultados/log_strings.txt 2>&1
if [ $? -eq 0 ]; then
    echo -e "${GREEN}✓ Pasó correctamente${NC}"
else
    echo -e "${RED}✗ Falló inesperadamente${NC}"
fi

# Test 4: Comentarios
echo -e "\n${YELLOW}Test 4: Prueba de comentarios${NC}"
./analizador test_ok_comentarios.txt  > resultados/log_comentarios.txt 2>&1
if [ $? -eq 0 ]; then
    echo -e "${GREEN}✓ Pasó correctamente${NC}"
else
    echo -e "${RED}✗ Falló inesperadamente${NC}"
fi

# Test 5: Operadores
echo -e "\n${YELLOW}Test 5: Prueba de operadores${NC}"
./analizador test_ok_operadores.txt  > resultados/log_operadores.txt 2>&1
if [ $? -eq 0 ]; then
    echo -e "${GREEN}✓ Pasó correctamente${NC}"
else
    echo -e "${RED}✗ Falló inesperadamente${NC}"
fi

# Test 6: Números
echo -e "\n${YELLOW}Test 6: Prueba de números${NC}"
./analizador test_ok_numeros.txt > resultados/log_numeros.txt 2>&1
if [ $? -eq 0 ]; then
    echo -e "${GREEN}✓ Pasó correctamente${NC}"
else
    echo -e "${RED}✗ Falló inesperadamente${NC}"
fi

# Test 7: Identificadores
echo -e "\n${YELLOW}Test 7: Prueba de identificadores${NC}"
./analizador test_ok_identificadores.txt  > resultados/log_identificadores.txt 2>&1
if [ $? -eq 0 ]; then
    echo -e "${GREEN}✓ Pasó correctamente${NC}"
else
    echo -e "${RED}✗ Falló inesperadamente${NC}"
fi

echo -e "\n=========================================="
echo "PRUEBAS CON CASOS DE ERROR"
echo "=========================================="

# Test error 1: Float malformado
echo -e "\n${YELLOW}Test Error 1: ERR_FLOAT_MALFORMED${NC}"
./analizador test_err_float_malformed.txt > resultados/log_err_float.txt 2>&1
if [ $? -ne 0 ]; then
    echo -e "${GREEN}✓ Detectó el error correctamente${NC}"
    grep "Número decimal mal formado" resultados/log_err_float.txt
else
    echo -e "${RED}✗ No detectó el error${NC}"
fi

# Test error 2: Int malformado
echo -e "\n${YELLOW}Test Error 2: ERR_INT_MALFORMED${NC}"
./analizador test_err_int_malformed.txt  > resultados/log_err_int.txt 2>&1
if [ $? -ne 0 ]; then
    echo -e "${GREEN}✓ Detectó el error correctamente${NC}"
    grep "contiene caracteres no válidos" resultados/log_err_int.txt
else
    echo -e "${RED}✗ No detectó el error${NC}"
fi

# Test error 3: Identificador inválido
echo -e "\n${YELLOW}Test Error 3: ERR_IDENTIFIER_INVALID${NC}"
./analizador test_err_identifier_invalid.txt  > resultados/log_err_id.txt 2>&1
if [ $? -ne 0 ]; then
    echo -e "${GREEN}✓ Detectó el error correctamente${NC}"
    grep "Token no reconocido" resultados/log_err_id.txt
else
    echo -e "${RED}✗ No detectó el error${NC}"
fi

# Test error 4: Token desconocido
echo -e "\n${YELLOW}Test Error 4: ERR_UNKNOWN_TOKEN${NC}"
./analizador test_err_unknown_token.txt  > resultados/log_err_token.txt 2>&1
if [ $? -ne 0 ]; then
    echo -e "${GREEN}✓ Detectó el error correctamente${NC}"
    grep "Token no reconocido" resultados/log_err_token.txt
else
    echo -e "${RED}✗ No detectó el error${NC}"
fi

# Test error 5: String sin cerrar
echo -e "\n${YELLOW}Test Error 5: ERR_STRING_UNCLOSED${NC}"
./analizador test_err_string_unclosed.txt > resultados/log_err_string.txt 2>&1
if [ $? -ne 0 ]; then
    echo -e "${GREEN}✓ Detectó el error correctamente${NC}"
    grep "Cadena no cerrada" resultados/log_err_string.txt
else
    echo -e "${RED}✗ No detectó el error${NC}"
fi

# Test error 6: Comentario sin cerrar
echo -e "\n${YELLOW}Test Error 6: ERR_COMMENT_UNCLOSED${NC}"
./analizador test_err_comment_unclosed.txt > resultados/log_err_comment.txt 2>&1
if [ $? -ne 0 ]; then
    echo -e "${GREEN}✓ Detectó el error correctamente${NC}"
    grep "Comentario no cerrado" resultados/log_err_comment.txt
else
    echo -e "${RED}✗ No detectó el error${NC}"
fi

# Test error 7: Carácter inválido
echo -e "\n${YELLOW}Test Error 7: ERR_CHAR_INVALID ($ inválido)${NC}"
./analizador test_err_char_invalid.txt > resultados/log_err_char.txt 2>&1
if [ $? -ne 0 ]; then
    echo -e "${GREEN}✓ Detectó el error correctamente${NC}"
    grep "Token no reconocido" resultados/log_err_char.txt
else
    echo -e "${RED}✗ No detectó el error${NC}"
fi

echo -e "\n=========================================="
echo "RESUMEN DE PRUEBAS"
echo "=========================================="
echo "Los resultados detallados están en el directorio 'resultados/'"
echo "- Archivos log_*.txt contienen la salida del programa"
echo "- Archivos out_*.txt contienen los tokens generados (cuando hay éxito)"
