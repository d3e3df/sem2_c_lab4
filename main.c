#include "btree.h"
#include <ctype.h>

char* trim(char* str) {
    while (isspace((unsigned char)*str)) str++;
    return str;
}

bool is_alpha_string(const char* str) {
    while (*str) {
        if (!((*str >= 'a' && *str <= 'z') || 
              (*str >= 'A' && *str <= 'Z'))) {
            return false;
        }
        str++;
    }
    return true;
}

void process_command(BTree* tree, const char* line, FILE* output) {
    char cmd_line[256];
    strcpy(cmd_line, line);
    
    char* cmd_str = trim(cmd_line);
    if (cmd_str[0] == '\0' || cmd_str[0] == '#') {
        return;
    }
    
    int op;
    char key[KEY_MAX_LEN + 1];
    double value;
    
    if (sscanf(cmd_str, "%d", &op) != 1) {
        fprintf(output, "Ошибка: неверный формат команды\n");
        return;
    }
    
    fprintf(output, "%s\n", line);
    
    switch (op) {
        case 1: // Добавление
            if (sscanf(cmd_str, "%d %6s %lf", &op, key, &value) == 3) {
                if (!is_alpha_string(key)) {
                    fprintf(output, "  Ошибка: ключ должен содержать только латинские буквы\n");
                    break;
                }
                double existing;
                if (btree_search(tree->root, key, &existing)) {
                    fprintf(output, "  Ошибка: ключ '%s' уже существует\n", key);
                } else {
                    btree_insert(tree, key, value);
                    fprintf(output, "  Добавлен: %s = %.2f\n", key, value);
                }
            } else {
                fprintf(output, "  Ошибка: формат добавления: 1 <ключ> <значение>\n");
            }
            break;
            
        case 2: // Удаление
            if (sscanf(cmd_str, "%d %6s", &op, key) == 2) {
                if (btree_delete(tree, key)) {
                    fprintf(output, "  Удалён: %s\n", key);
                } else {
                    fprintf(output, "  Ошибка: ключ '%s' не найден\n", key);
                }
            } else {
                fprintf(output, "  Ошибка: формат удаления: 2 <ключ>\n");
            }
            break;
            
        case 3: // Печать
            fprintf(output, "  Дерево:\n");
            if (tree->root->num_keys == 0) {
                fprintf(output, "    (пустое дерево)\n");
            } else {
                btree_print_to_file(tree->root, 1, output);
            }
            break;
            
        case 4: // Поиск
            if (sscanf(cmd_str, "%d %6s", &op, key) == 2) {
                double found_value;
                if (btree_search(tree->root, key, &found_value)) {
                    fprintf(output, "  Найдено: %s = %.2f\n", key, found_value);
                } else {
                    fprintf(output, "  Не найдено: ключ '%s' отсутствует\n", key);
                }
            } else {
                fprintf(output, "  Ошибка: формат поиска: 4 <ключ>\n");
            }
            break;
            
        default:
            fprintf(output, "  Ошибка: неизвестная операция %d\n", op);
            break;
    }
}

void interactive_mode(BTree* tree) {
    printf("B-дерево (порядок 2)\n");
    printf("Команды:\n");
    printf("  1 <ключ> <значение> - добавить\n");
    printf("  2 <ключ>            - удалить\n");
    printf("  3                   - печать дерева\n");
    printf("  4 <ключ>            - поиск\n");
    printf("  q                   - выход\n\n");
    
    char input[256];
    while (1) {
        printf("> ");
        if (fgets(input, sizeof(input), stdin) == NULL) break;
        
        input[strcspn(input, "\n")] = '\0';
        
        if (strcmp(input, "q") == 0 || strcmp(input, "quit") == 0) {
            break;
        }
        
        process_command(tree, input, stdout);
    }
}

void file_mode(BTree* tree, const char* input_file, const char* output_file) {
    FILE* fin = fopen(input_file, "r");
    if (!fin) {
        printf("Ошибка: не удалось открыть файл %s\n", input_file);
        return;
    }
    
    FILE* fout = fopen(output_file, "w");
    if (!fout) {
        printf("Ошибка: не удалось создать файл %s\n", output_file);
        fclose(fin);
        return;
    }
    
    char line[256];
    int line_num = 0;
    
    while (fgets(line, sizeof(line), fin)) {
        line_num++;
        line[strcspn(line, "\n")] = '\0';
        process_command(tree, line, fout);
    }
    
    printf("Обработано %d команд. Результат в файле %s\n", line_num, output_file);
    
    fclose(fin);
    fclose(fout);
}

int main(int argc, char* argv[]) {
    BTree* tree = btree_create();
    
    if (argc == 3) {
        file_mode(tree, argv[1], argv[2]);
    } else {
        interactive_mode(tree);
    }
    
    btree_destroy(tree->root);
    free(tree);
    
    return 0;
}