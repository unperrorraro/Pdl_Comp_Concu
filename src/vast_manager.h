#include <err.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_VAST_NODES 1000
#define MAX_STACK 1000

typedef struct {
  char type[64];
  char value[128];
  int line;
  int parent_index;
} VastNode;
void init_vast_generator();
void vast_add_node(const char *node_type, const char *value, int line);
void vast_start_children(const char *parent_type);
void vast_end_children();
void save_ast_to_file(const char *filename);

int check_graphviz_installed();
void convert_dot_to_png(const char *dot_file, const char *png_file);
