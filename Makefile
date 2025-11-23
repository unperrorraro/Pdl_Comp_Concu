CC = gcc
CFLAGS = -std=c99 -g -D_POSIX_C_SOURCE=200809L -Wno-unused-variable -Wno-unused-function
SRC = $(wildcard src/*.c)
OBJ = $(SRC:src/%.c=bin/%.o)
TARGET = compilador

RESULTS_DIR = tests/resultados
OK_DIR = $(RESULTS_DIR)/correcto
ERR_DIR = $(RESULTS_DIR)/incorrecto
# Regla principal
all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)

bin/%.o: src/%.c
	@mkdir -p bin
	$(CC) $(CFLAGS) -c $< -o $@
	
# Reglas de limpieza
clean:
	rm -f $(OBJ) $(TARGET) *.dot *.png *.pdf *.txt Parse*.txt test*_correcto_mini.txt test*_error_mini.txt

# Crear archivos de prueba
create-tests:	
	@mkdir -p tests
	@mkdir -p $(RESULTS_DIR)
	@mkdir -p $(OK_DIR)
	@mkdir -p $(ERR_DIR)
	./$(TARGET) --create-tests

# Ejecutar todos los tests

tests: $(TARGET) create-tests
	@echo "=== EJECUTANDO TODOS LOS TESTS ==="
	@echo ""

	@echo "✅ TESTS CORRECTOS (deben pasar):"
	@echo ""

	@echo "1. Variable simple:"
	@mkdir -p $(OK_DIR)/test1_correcto_mini
	./$(TARGET) tests/test1_correcto_mini.txt \
		--trace $(OK_DIR)/test1_correcto_mini/Parse1_Descendente.txt \
		--ast $(OK_DIR)/test1_correcto_mini/test1.ast.dot
	@echo ""

	@echo "2. Función simple:"
	@mkdir -p $(OK_DIR)/test2_correcto_mini
	./$(TARGET) tests/test2_correcto_mini.txt \
		--trace $(OK_DIR)/test2_correcto_mini/Parse2_Descendente.txt \
		--ast $(OK_DIR)/test2_correcto_mini/test2.ast.dot
	@echo ""

	@echo "3. Múltiples declaraciones:"
	@mkdir -p $(OK_DIR)/test3_correcto_mini
	./$(TARGET) tests/test3_correcto_mini.txt \
		--trace $(OK_DIR)/test3_correcto_mini/Parse3_Descendente.txt \
		--ast $(OK_DIR)/test3_correcto_mini/test3.ast.dot
	@echo ""

	@echo "4. If simple:"
	@mkdir -p $(OK_DIR)/test4_correcto_mini
	./$(TARGET) tests/test4_correcto_mini.txt \
		--trace $(OK_DIR)/test4_correcto_mini/Parse4_Descendente.txt \
		--ast $(OK_DIR)/test4_correcto_mini/test4.ast.dot
	@echo ""

	@echo "❌ TESTS CON ERRORES (deben fallar):"
	@echo ""

	@echo "5. Falta punto y coma:"
	@mkdir -p $(ERR_DIR)/test1_error_mini
	-./$(TARGET) tests/test1_error_mini.txt \
		--trace $(ERR_DIR)/test1_error_mini/Parse5_Descendente_Erroneo.txt
	@echo ""

	@echo "6. Paréntesis mal:"
	@mkdir -p $(ERR_DIR)/test2_error_mini
	-./$(TARGET) tests/test2_error_mini.txt \
		--trace $(ERR_DIR)/test2_error_mini/Parse6_Descendente_Erroneo.txt
	@echo ""

	@echo "7. Expresión incompleta:"
	@mkdir -p $(ERR_DIR)/test3_error_mini
	-./$(TARGET) tests/test3_error_mini.txt \
		--trace $(ERR_DIR)/test3_error_mini/Parse7_Descendente_Erroneo.txt
	@echo ""

	@echo "8. Comparación incompleta:"
	@mkdir -p $(ERR_DIR)/test4_error_mini
	-./$(TARGET) tests/test4_error_mini.txt \
		--trace $(ERR_DIR)/test4_error_mini/Parse8_Descendente_Erroneo.txt
	@echo ""

	@echo "=== TESTS COMPLETADOS ==="
# Tests individuales correctos

test1: $(TARGET)
	@mkdir -p $(OK_DIR)/test1
	./$(TARGET) test1_correcto_mini.txt \
		--trace $(OK_DIR)/test1/Parse1_Descendente.txt \
		--ast   $(OK_DIR)/test1/test1.ast.dot

test2: $(TARGET)
	@mkdir -p $(OK_DIR)/test2
	./$(TARGET) test2_correcto_mini.txt \
		--trace $(OK_DIR)/test2/Parse2_Descendente.txt \
		--ast   $(OK_DIR)/test2/test2.ast.dot

test3: $(TARGET)
	@mkdir -p $(OK_DIR)/test3
	./$(TARGET) test3_correcto_mini.txt \
		--trace $(OK_DIR)/test3/Parse3_Descendente.txt \
		--ast   $(OK_DIR)/test3/test3.ast.dot

test4: $(TARGET)
	@mkdir -p $(OK_DIR)/test4
	./$(TARGET) test4_correcto_mini.txt \
		--trace $(OK_DIR)/test4/Parse4_Descendente.txt \
		--ast   $(OK_DIR)/test4/test4.ast.dot
# Tests individuales con errores

test-error1: $(TARGET)
	@mkdir -p $(ERR_DIR)/test1_error
	-./$(TARGET) test1_error_mini.txt \
		--trace $(ERR_DIR)/test1_error/Parse5_Descendente_Erroneo.txt

test-error2: $(TARGET)
	@mkdir -p $(ERR_DIR)/test2_error
	-./$(TARGET) test2_error_mini.txt \
		--trace $(ERR_DIR)/test2_error/Parse6_Descendente_Erroneo.txt

test-error3: $(TARGET)
	@mkdir -p $(ERR_DIR)/test3_error
	-./$(TARGET) test3_error_mini.txt \
		--trace $(ERR_DIR)/test3_error/Parse7_Descendente_Erroneo.txt

test-error4: $(TARGET)
	@mkdir -p $(ERR_DIR)/test4_error
	-./$(TARGET) test4_error_mini.txt \
		--trace $(ERR_DIR)/test4_error/Parse8_Descendente_Erroneo.txt
# Solo tests correctos

tests-correctos: $(TARGET)
	@echo "=== EJECUTANDO SOLO TESTS CORRECTOS ==="
	@mkdir -p $(OK_DIR)/test1
	@mkdir -p $(OK_DIR)/test2
	@mkdir -p $(OK_DIR)/test3
	@mkdir -p $(OK_DIR)/test4

	@./$(TARGET) test1_correcto_mini.txt \
		--trace $(OK_DIR)/test1/Parse1_Descendente.txt \
		--ast   $(OK_DIR)/test1/test1.ast.dot

	@./$(TARGET) test2_correcto_mini.txt \
		--trace $(OK_DIR)/test2/Parse2_Descendente.txt \
		--ast   $(OK_DIR)/test2/test2.ast.dot

	@./$(TARGET) test3_correcto_mini.txt \
		--trace $(OK_DIR)/test3/Parse3_Descendente.txt \
		--ast   $(OK_DIR)/test3/test3.ast.dot

	@./$(TARGET) test4_correcto_mini.txt \
		--trace $(OK_DIR)/test4/Parse4_Descendente.txt \
		--ast   $(OK_DIR)/test4/test4.ast.dot
# Solo tests con errores

tests-errores: $(TARGET)
	@echo "=== EJECUTANDO SOLO TESTS CON ERRORES ==="

	@mkdir -p $(ERR_DIR)/test1_error
	@mkdir -p $(ERR_DIR)/test2_error
	@mkdir -p $(ERR_DIR)/test3_error
	@mkdir -p $(ERR_DIR)/test4_error

	@-./$(TARGET) test1_error_mini.txt \
		--trace $(ERR_DIR)/test1_error/Parse5_Descendente_Erroneo.txt

	@-./$(TARGET) test2_error_mini.txt \
		--trace $(ERR_DIR)/test2_error/Parse6_Descendente_Erroneo.txt

	@-./$(TARGET) test3_error_mini.txt \
		--trace $(ERR_DIR)/test3_error/Parse7_Descendente_Erroneo.txt

	@-./$(TARGET) test4_error_mini.txt \
		--trace $(ERR_DIR)/test4_error/Parse8_Descendente_Erroneo.txt
# Tests con traza y AST

test-trace: $(TARGET)
	@echo "=== PRUEBAS CON TRAZA Y AST ==="

	@mkdir -p $(OK_DIR)/test1_trace
	./$(TARGET) test1_correcto_mini.txt \
		--trace $(OK_DIR)/test1_trace/Parse1.txt \
		--ast   $(OK_DIR)/test1_trace/test1.ast.dot

	@mkdir -p $(OK_DIR)/test2_trace
	./$(TARGET) test2_correcto_mini.txt \
		--trace $(OK_DIR)/test2_trace/Parse2.txt \
		--ast   $(OK_DIR)/test2_trace/test2.ast.dot
# Convertir DOT a PNG
%.png: %.dot
	dot -Tpng $< -o $@

# Visualizar árboles de tests correctos
visualize: test1.ast.png test2.ast.png test3.ast.png test4.ast.png
	@echo "Árboles AST generados:"
	@ls -la *.ast.png
	@echo "Abre los archivos .png para ver los árboles sintácticos"

# Generar todos los PNG
pngs: test1.ast.png test2.ast.png test3.ast.png test4.ast.png

# Generar PDFs (alternativa)
%.pdf: %.dot
	dot -Tpdf $< -o $@

pdfs: test1.ast.pdf test2.ast.pdf test3.ast.pdf test4.ast.pdf

# Ver archivos de traza generados
show-traces:
	@echo "=== ARCHIVOS DE TRAZA GENERADOS ==="
	@ls -la Parse*.txt 2>/dev/null || echo "No hay archivos de traza"
	@echo ""
	@echo "=== CONTENIDO DE TRAZAS ==="
	@for file in Parse*.txt 2>/dev/null; do \
		echo "--- $$file ---"; \
		cat $$file; \
		echo ""; \
	done || echo "No hay archivos de traza para mostrar"

# Ver archivos de prueba
show-tests:
	@echo "=== ARCHIVOS DE PRUEBA ==="
	@echo "✅ Tests correctos:"
	@for file in test*_correcto_mini.txt 2>/dev/null; do \
		echo "--- $$file ---"; \
		cat $$file; \
		echo ""; \
	done || echo "No hay tests correctos"
	@echo "❌ Tests con errores:"
	@for file in test*_error_mini.txt 2>/dev/null; do \
		echo "--- $$file ---"; \
		cat $$file; \
		echo ""; \
	done || echo "No hay tests con errores"

# Instalar dependencias (Graphviz para visualizar AST)
install-deps:
	@echo "Instalando Graphviz para visualizar árboles AST..."
	sudo apt-get update
	sudo apt-get install -y graphviz

# Ayuda actualizada
help:
	@echo "=== OPCIONES DEL MAKEFILE ==="
	@echo "make all             - Compilar el compilador"
	@echo "make clean           - Limpiar archivos generados"
	@echo "make create-tests    - Crear archivos de prueba nuevos"
	@echo "make tests           - Ejecutar todos los tests"
	@echo "make tests-correctos - Ejecutar solo tests correctos"
	@echo "make tests-errores   - Ejecutar solo tests con errores"
	@echo "make test1,2,3,4     - Tests correctos individuales"
	@echo "make test-error1,2,3,4 - Tests con errores individuales"
	@echo "make test-trace      - Pruebas con traza y AST"
	@echo "make visualize       - Generar y mostrar árboles AST"
	@echo "make show-traces     - Mostrar archivos de traza generados"
	@echo "make show-tests      - Mostrar contenido de archivos de prueba"
	@echo "make pngs            - Generar imágenes PNG de árboles"
	@echo "make pdfs            - Generar PDFs de árboles"
	@echo "make install-deps    - Instalar Graphviz (para visualizar árboles)"
	@echo ""
	@echo "=== TESTS DISPONIBLES ==="
	@echo "✅ Correctos: test1_correcto_mini.txt (variable)"
	@echo "✅ Correctos: test2_correcto_mini.txt (función)"
	@echo "✅ Correctos: test3_correcto_mini.txt (múltiples)"
	@echo "✅ Correctos: test4_correcto_mini.txt (if)"
	@echo "❌ Errores:   test1_error_mini.txt (falta ;)"
	@echo "❌ Errores:   test2_error_mini.txt (paréntesis mal)"
	@echo "❌ Errores:   test3_error_mini.txt (expresión incompleta)"
	@echo "❌ Errores:   test4_error_mini.txt (comparación incompleta)"



rebuild: clean
	$(MAKE) all


# Dependencias
parser.o: parser.h token.h tabla.h trace_manager.h
main.o: parser.h estados.h token.h tabla.h trace_manager.h
trace_manager.o: trace_manager.h
tabla.o: tabla.h estados.h token.h
token.o: token.h
estados.o: estados.h token.h error_manager.h
error_manager.o: error_manager.h

.PHONY: all clean tests create-tests test1 test2 test3 test4 \
        test-error1 test-error2 test-error3 test-error4 \
        tests-correctos tests-errores test-trace visualize \
        pngs pdfs show-traces show-tests install-deps help
