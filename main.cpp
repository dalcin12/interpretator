#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iterator>
#include <memory>
#define MAX_SIZE 1024

enum {
    TOKEN_NUMBER, // número                 0
    TOKEN_IDENTIFIER, // nome da variável   1
    TOKEN_VAR, // var                       2
    TOKEN_IF, // if                         3
    TOKEN_ENDIF, // fim do if               4
    TOKEN_WHILE, // enquanto                5
    TOKEN_ENDWHILE, // fim do enquanto      6
    TOKEN_STRING, // string                 7
    TOKEN_PRINT, // print                   8
    TOKEN_EQUALS, // =                      9
    TOKEN_EQUAL, // ==                      10
    TOKEN_PLUS, // +                        11
    TOKEN_MINUS, // -                       12
    TOKEN_STAR, // *                        13
    TOKEN_SLASH, // /                       14
    TOKEN_GREATERTHAN, // >                 15
    TOKEN_LESSERTHAN, // <                  16
    TOKEN_NULL, //                          17
    TOKEN_EOF //                            18
};

typedef struct {
    int TOKEN_TYPE;
    char* TOKEN_VALUE;
} TOKEN;

typedef struct {
    char* VARIABLE_NAME;
    int VARIABLE_VALUE;
} VARIABLE;

// -------------------- Variáveis globais --------------------

int totalWords = 0;
TOKEN tokens[MAX_SIZE];
VARIABLE variables[MAX_SIZE];
int totalVariables = 0;

// -------------------- ///////////////// --------------------

int identify_token(char* word) {
    if (strcmp(word, "var") == 0)       return TOKEN_VAR;
    if (strcmp(word, "print") == 0)     return TOKEN_PRINT;
    if (strcmp(word, "if") == 0)        return TOKEN_IF;
    if (strcmp(word, "endif") == 0)     return TOKEN_ENDIF;
    if (strcmp(word, "while") == 0)     return TOKEN_WHILE;
    if (strcmp(word, "endwhile") == 0)  return TOKEN_ENDWHILE;
    if (strcmp(word, "=") == 0)         return TOKEN_EQUALS;

    if (strcmp(word, "+") == 0)         return TOKEN_PLUS;
    if (strcmp(word, "-") == 0)         return TOKEN_MINUS;
    if (strcmp(word, "*") == 0)         return TOKEN_STAR;
    if (strcmp(word, "/") == 0)         return TOKEN_SLASH;
    if (strcmp(word, ">") == 0)         return TOKEN_GREATERTHAN;
    if (strcmp(word, "<") == 0)         return TOKEN_LESSERTHAN;
    if (strcmp(word, "==") == 0)        return TOKEN_EQUAL;
    if (strcmp(word, "EOF") == 0)       return TOKEN_EOF;

    if (isdigit(word[0]))               return TOKEN_NUMBER;
    if (isalpha(word[0]))               return TOKEN_IDENTIFIER;

    return TOKEN_NULL;
}

void tokenization() {
    // -------------------- 1. Coletando todo o código do arquivo .txt --------------------

    FILE *file = fopen("test.txt", "r");
    if (file == nullptr) {
        perror("Erro ao abrir o arquivo!\n");
    }

    char** codeText = nullptr;
    char buffer[MAX_SIZE];

    while (fscanf(file, "%99s", buffer) != EOF) {
        codeText = (char **)realloc(codeText, (totalWords + 1) * sizeof(char *));
        codeText[totalWords] = strdup(buffer);
        totalWords++;
    }


    // -------------------- 2. Classificação de cada palavra do código --------------------

    for (int i = 0; i < totalWords; i++) {
        tokens[i].TOKEN_VALUE = codeText[i];
    }


    for (int i = 0; i < totalWords; i++) {
        tokens[i].TOKEN_TYPE = identify_token(tokens[i].TOKEN_VALUE);
    }


    // -------------------- 3. Liberação de memória --------------------

};

int get_operation(double first_value, double second_value, int symbol, int* i, int finalizer_token) {
    switch (symbol) {
        case TOKEN_EQUAL: {
            if (first_value == second_value) {
                *i += 3;
            } else {
                while (tokens[*i].TOKEN_TYPE != finalizer_token) (*i)++;
            }

            return 1;
        }

        case TOKEN_GREATERTHAN: {
            if (first_value > second_value) {
                *i += 3;
            } else {
                while (tokens[*i].TOKEN_TYPE != finalizer_token) (*i)++;
            }

            return 1;
        }

        case TOKEN_LESSERTHAN: {
            if (first_value < second_value) {
                *i += 3;
            } else {
                while (tokens[*i].TOKEN_TYPE != finalizer_token) (*i)++;
            }

            return 1;
        }

        default: {
            return 0;
        }
    }
}

VARIABLE get_variable(char* name) {
    for (int i = 0; i < totalVariables; i++) {
        if (strcmp(variables[i].VARIABLE_NAME, name) == 0) {
            return variables[i];
        }
    }
    return {};
}

int get_variable_index(char* name) {
    for (int i = 0; i < totalVariables; i++) {
        if (strcmp(variables[i].VARIABLE_NAME, name) == 0) {
            return i;
        }
    }
    return -1;
}

void set_variable(char* name, double value) {
    int index = get_variable_index(name);

    if (index != -1) {
        variables[index].VARIABLE_VALUE = value;
        free(name);
    } else {
        variables[totalVariables].VARIABLE_NAME = name;
        variables[totalVariables].VARIABLE_VALUE = value;
        totalVariables++;
    }
}

int interpretation() {
    for (int i = 0; i < totalWords; i++) {
        switch (tokens[i].TOKEN_TYPE) {
            case TOKEN_VAR: {
                char* var_name = strdup(tokens[i + 1].TOKEN_VALUE);
                if (tokens[i + 4].TOKEN_TYPE == TOKEN_PLUS || tokens[i + 4].TOKEN_TYPE == TOKEN_MINUS || tokens[i + 4].TOKEN_TYPE == TOKEN_STAR || tokens[i + 4].TOKEN_TYPE == TOKEN_SLASH) {
                    // OPERAÇÕES
                    double first_value = strtod(tokens[i + 3].TOKEN_VALUE, nullptr);
                    if (tokens[i + 3].TOKEN_TYPE == TOKEN_IDENTIFIER) {
                        first_value = get_variable(tokens[i + 3].TOKEN_VALUE).VARIABLE_VALUE;
                    }

                    double second_value = strtod(tokens[i + 5].TOKEN_VALUE, nullptr);
                    if (tokens[i + 5].TOKEN_TYPE == TOKEN_IDENTIFIER) {
                        second_value = get_variable(tokens[i + 5].TOKEN_VALUE).VARIABLE_VALUE;
                    }

                    switch (tokens[i + 4].TOKEN_TYPE) {
                        case TOKEN_PLUS: {
                            set_variable(var_name, first_value + second_value);
                            break;
                        }

                        case TOKEN_MINUS: {
                            set_variable(var_name, first_value - second_value);
                            break;
                        }

                        case TOKEN_STAR: {
                            set_variable(var_name, first_value * second_value);
                            break;
                        }

                        case TOKEN_SLASH: {
                            set_variable(var_name, first_value / second_value);
                            break;
                        }

                        default:
                            perror("Erro ao realizar a operacao!");
                            return 1;

                    }
                    i += 2;
                } else {
                    double var_value = strtod(tokens[i + 3].TOKEN_VALUE, nullptr); // apenas para inteiros, string fazer depois
                    set_variable(var_name, var_value);
                }
                i += 3;
                break;
            }

            case TOKEN_PRINT: {
                double value = 0;
                value = strtod(tokens[i + 1].TOKEN_VALUE, nullptr);
                if (tokens[i + 1].TOKEN_TYPE == TOKEN_IDENTIFIER) {
                    value = get_variable(tokens[i + 1].TOKEN_VALUE).VARIABLE_VALUE;
                }
                printf("%.2f\n", value);
                i += 1;
                break;
            }

            case TOKEN_IF: {
                double first_value = strtod(tokens[i + 1].TOKEN_VALUE, nullptr);
                if (tokens[i + 1].TOKEN_TYPE == TOKEN_IDENTIFIER) {
                    first_value = get_variable(tokens[i + 1].TOKEN_VALUE).VARIABLE_VALUE;
                }

                int symbol = tokens[i + 2].TOKEN_TYPE;
                double second_value = strtod(tokens[i + 3].TOKEN_VALUE, nullptr);
                if (tokens[i + 3].TOKEN_TYPE == TOKEN_IDENTIFIER) {
                    second_value = get_variable(tokens[i + 3].TOKEN_VALUE).VARIABLE_VALUE;
                }

                if (get_operation(first_value, second_value, symbol, &i, TOKEN_ENDIF)) {
                    break;
                } else {
                    perror("Erro ao obter a operacao!");
                    return 1;
                }

            }

            case TOKEN_ENDIF: {
                break;
            }

            case TOKEN_WHILE: {
                while (tokens[i].TOKEN_TYPE != TOKEN_ENDWHILE) {
                    i++;
                }
                i--;
                break;
            }

            case TOKEN_ENDWHILE: {
                int cont = 0;
                while (tokens[i].TOKEN_TYPE != TOKEN_WHILE) {
                    i--;
                    cont++;
                }
                double first_value = strtod(tokens[i + 1].TOKEN_VALUE, nullptr);
                if (tokens[i + 1].TOKEN_TYPE == TOKEN_IDENTIFIER) {
                    first_value = get_variable(tokens[i + 1].TOKEN_VALUE).VARIABLE_VALUE;
                }

                double second_value = strtod(tokens[i + 3].TOKEN_VALUE, nullptr);
                if (tokens[i + 3].TOKEN_TYPE == TOKEN_IDENTIFIER) {
                    second_value = get_variable(tokens[i + 3].TOKEN_VALUE).VARIABLE_VALUE;
                }

                int symbol = tokens[i + 2].TOKEN_TYPE;
                int operation = get_operation(first_value, second_value, symbol, &i, TOKEN_WHILE);
                if (operation) {
                    break;
                } else {
                    i = i + cont;
                }
            }

            default: {
                // perror("Nao foi possivel definir um termo.");
                return 1;
            }

        }
    }
    return 0;
}

int main() {
    tokenization();
    interpretation();
    return 0;
}