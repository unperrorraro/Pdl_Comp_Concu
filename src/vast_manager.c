#include "vast_manager.h"
// Variables para VASt
VastNode vast_nodes[MAX_VAST_NODES];
int vast_node_count = 0;
int vast_current_parent = -1;

int parent_stack[MAX_STACK];
int stack_top = -1;

// Inicializar generador VASt
void init_vast_generator() {
  vast_node_count = 0;
  vast_current_parent = -1;
  stack_top = -1;
}

// Añadir nodo VASt
void vast_add_node(const char *node_type, const char *value, int line) {
  if (vast_node_count < MAX_VAST_NODES) {
    strncpy(vast_nodes[vast_node_count].type, node_type, 63);
    if (value) {
      strncpy(vast_nodes[vast_node_count].value, value, 127);
    } else {
      vast_nodes[vast_node_count].value[0] = '\0';
    }
    vast_nodes[vast_node_count].line = line;
    vast_nodes[vast_node_count].parent_index = vast_current_parent;
    vast_node_count++;
  }
}

void vast_start_children(const char *parent_type) {

  if (stack_top < MAX_STACK - 1) {
    parent_stack[++stack_top] = vast_current_parent;
  }
  for (int i = vast_node_count - 1; i >= 0; i--) {
    if (strcmp(vast_nodes[i].type, parent_type) == 0) {
      vast_current_parent = i;
      break;
    }
  }
}

void vast_end_children() {
  if (stack_top >= 0) {
    vast_current_parent = parent_stack[stack_top--];
  } else {
    vast_current_parent = -1;
  }
}

void save_ast_to_file(const char *filename) {
  FILE *file = fopen(filename, "w");
  if (!file) {
    printf("Error: No se pudo crear archivo AST %s\n", filename);
    return;
  }

  fprintf(file, "digraph AST {\n");
  fprintf(file, "  node [shape=box, fontname=\"Arial\"];\n");
  fprintf(file, "  rankdir=TB;\n\n");

  // Generar nodos
  for (int i = 0; i < vast_node_count; i++) {
    char label[256];
    if (vast_nodes[i].value[0] != '\0') {
      snprintf(label, sizeof(label), "%s\\n%s", vast_nodes[i].type,
               vast_nodes[i].value);
    } else {
      snprintf(label, sizeof(label), "%s", vast_nodes[i].type);
    }
    fprintf(file, "  node%d [label=\"%s\"];\n", i, label);
  }

  fprintf(file, "\n");

  // Generar conexiones
  for (int i = 0; i < vast_node_count; i++) {
    if (vast_nodes[i].parent_index != -1) {
      fprintf(file, "  node%d -> node%d;\n", vast_nodes[i].parent_index, i);
    }
  }

  fprintf(file, "}\n");
  fclose(file);
  printf("Árbol AST guardado en: %s\n", filename);
}

int check_graphviz_installed() {
  return system("dot -V > /dev/null 2>&1") == 0;
}

// Función para convertir DOT a PNG
void convert_dot_to_png(const char *dot_file, const char *png_file) {
  char command[512];
  snprintf(command, sizeof(command), "dot -Tpng \"%s\" -o \"%s\"", dot_file,
           png_file);

  printf("Convirtiendo %s a %s...\n", dot_file, png_file);
  int result = system(command);

  if (result == 0) {
    printf("Conversión ok: %s\n", png_file);
  } else {
    printf("Error conversion\n");
    printf("Dependencia graphviz\n");
  }
}
