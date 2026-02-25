#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define TAM_BUFFER 100

static void trim(char *s) {
    size_t len = strlen(s);
    while (len > 0 && isspace((unsigned char)s[len - 1])) s[--len] = '\0';
    size_t start = 0;
    while (s[start] && isspace((unsigned char)s[start])) start++;
    if (start > 0) memmove(s, s + start, strlen(s + start) + 1);
}

static void substituir_virgula_por_ponto(char *s) {
    for (char *p = s; *p; ++p) if (*p == ',') *p = '.';
}

static int parece_numero(const char *s) {
    int i = 0, tem_digito = 0, pontos = 0;
    if (s[i] == '+' || s[i] == '-') i++;
    for (; s[i]; i++) {
        if (isdigit((unsigned char)s[i])) tem_digito = 1;
        else if (s[i] == '.') { pontos++; if (pontos > 1) return 0; }
        else return 0;
    }
    return tem_digito;
}

static float ler_float(const char *a) {
    char buf[TAM_BUFFER];
    while (1) {
        printf("%s", a);
        if (!fgets(buf, sizeof(buf), stdin)) {
            fprintf(stderr, "Erro de leitura.\n");
            exit(1);
        }
        trim(buf);
        substituir_virgula_por_ponto(buf);
        if (!*buf || !parece_numero(buf)) {
            printf("Entrada invalida. Tente novamente (ex.: 123.45 ou 123,45).\n");
            continue;
        }
        char *endptr = NULL;
        float val = strtof(buf, &endptr);
        if (endptr && *endptr == '\0') return val;
        printf("Entrada invalida. Tente novamente.\n");
    }
}

int main() {
    float distancia = ler_float("Digite a distancia da viagem em km: ");
    float preco     = ler_float("Digite o preco do litro do combustivel: ");

    if (distancia < 0.0f || preco < 0.0f) {
        printf("Valores negativos nao sao permitidos.\n");
        return 1;
    }

    float gasto_total = (distancia / 10.0f) * preco;
    printf("Gasto total com combustivel: R$ %.2f\n", gasto_total);
    return 0;
}