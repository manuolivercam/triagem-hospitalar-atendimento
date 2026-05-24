#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char cor[30];
    char categoria[30];
    int tempoEspera;
    int prioridadeNumerica; 
    int ehPreferencial;     
    int idOriginal;         
} Paciente;

void limparString(char *str) {
    char *inicio = str;
    
    while(isspace((unsigned char)*inicio)) inicio++;
    
    if(*inicio == 0) {
        *str = 0;
        return;
    }
    
    memmove(str, inicio, strlen(inicio) + 1);
    
    char *fim = str + strlen(str) - 1;
    while(fim > str && isspace((unsigned char)*fim)) {
        fim--;
    }
    fim[1] = '\0';
}

int obterNivelPrioridade(char *cor) {
    if (strcmp(cor, "Vermelho") == 0) return 1;
    if (strcmp(cor, "Laranja") == 0) return 2;
    if (strcmp(cor, "Amarelo") == 0) return 3;
    if (strcmp(cor, "Verde") == 0) return 4;
    if (strcmp(cor, "Azul") == 0) return 5;
    return 6; 
}

int verificarPreferencial(char *categoria) {
    if (strcmp(categoria, "N/A") == 0) return 0;
    return 1; 
}

void escalonarPrioridade(Paciente *p) {
    int nivelAtual = obterNivelPrioridade(p->cor);

    if (nivelAtual == 2 && p->tempoEspera > 10) {
        strcpy(p->cor, "Vermelho");
    }

    else if (nivelAtual == 3 && p->tempoEspera > 60) {
        strcpy(p->cor, "Laranja");
    }

    else if (nivelAtual == 4 && p->tempoEspera > 120) {
        strcpy(p->cor, "Amarelo");
    }

    else if (nivelAtual == 5 && p->tempoEspera > 240) {
        strcpy(p->cor, "Verde");
    }
    

    p->prioridadeNumerica = obterNivelPrioridade(p->cor);
}


int deveVirAntes(Paciente p1, Paciente p2) {
    if (p1.prioridadeNumerica < p2.prioridadeNumerica) return 1;
    if (p1.prioridadeNumerica > p2.prioridadeNumerica) return 0;
    
    if (p1.prioridadeNumerica == 1 || p1.prioridadeNumerica == 2) {
        return (p1.tempoEspera > p2.tempoEspera);
    }
    
    else {
        if (p1.ehPreferencial != p2.ehPreferencial) {
            return p1.ehPreferencial > p2.ehPreferencial; 
        }
        return (p1.tempoEspera > p2.tempoEspera);
    }
}

void merge(Paciente *arr, int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;

    Paciente *L = (Paciente *)malloc(n1 * sizeof(Paciente));
    Paciente *R = (Paciente *)malloc(n2 * sizeof(Paciente));

    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
    for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;
    
    while (i < n1 && j < n2) {
        
        if (deveVirAntes(R[j], L[i])) {
            arr[k] = R[j];
            j++;
        } else {
            arr[k] = L[i];
            i++;
        }
        k++;
    }

    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }

    free(L);
    free(R);
}

void mergeSort(Paciente *arr, int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Uso: %s <arquivo_entrada.csv>\n", argv[0]);
        return 1;
    }

    FILE *arquivoEntrada = fopen(argv[1], "r");
    if (!arquivoEntrada) {
        printf("Erro ao abrir arquivo de entrada.\n");
        return 1;
    }
    int capacidade = 100;
    int totalPacientes = 0;
    Paciente *listaPacientes = (Paciente *)malloc(capacidade * sizeof(Paciente));

    char linha[200];
    
    while (fgets(linha, sizeof(linha), arquivoEntrada)) {
        if (totalPacientes >= capacidade) {
            capacidade *= 2;
            listaPacientes = (Paciente *)realloc(listaPacientes, capacidade * sizeof(Paciente));
        }

        char *tokenCor = strtok(linha, ",");
        char *tokenCat = strtok(NULL, ",");
        char *tokenTempo = strtok(NULL, ",");

        if (tokenCor && tokenCat && tokenTempo) {
            char corLimpa[30], catLimpa[30];
            strcpy(corLimpa, tokenCor);
            strcpy(catLimpa, tokenCat);
            
            limparString(corLimpa);
            limparString(catLimpa);
            
            strcpy(listaPacientes[totalPacientes].cor, corLimpa);
            strcpy(listaPacientes[totalPacientes].categoria, catLimpa);
            listaPacientes[totalPacientes].tempoEspera = atoi(tokenTempo);
            
            listaPacientes[totalPacientes].prioridadeNumerica = obterNivelPrioridade(listaPacientes[totalPacientes].cor);
            listaPacientes[totalPacientes].ehPreferencial = verificarPreferencial(listaPacientes[totalPacientes].categoria);
            listaPacientes[totalPacientes].idOriginal = totalPacientes;
            
            escalonarPrioridade(&listaPacientes[totalPacientes]);
            listaPacientes[totalPacientes].ehPreferencial = verificarPreferencial(listaPacientes[totalPacientes].categoria);

            totalPacientes++;
        }
    }
    fclose(arquivoEntrada);
    mergeSort(listaPacientes, 0, totalPacientes - 1);

    FILE *arquivoSaida = fopen("OrdemDeAtendimentos.csv", "w");
    if (!arquivoSaida) {
        printf("Erro ao criar arquivo de saída.\n");
        free(listaPacientes);
        return 1;
    }

    for (int i = 0; i < totalPacientes; i++) {
        fprintf(arquivoSaida, "%s,%s,%d\n", 
                listaPacientes[i].cor, 
                listaPacientes[i].categoria, 
                listaPacientes[i].tempoEspera);
    }

    fclose(arquivoSaida);
    free(listaPacientes);

    return 0;
}