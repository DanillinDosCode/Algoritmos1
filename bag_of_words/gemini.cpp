#include <iostream>
#include <fstream>
#include <cstring>
#include <cctype>

using namespace std;

// Constantes para os limites do programa
#define MAX_DOCS 100        // Número máximo de documentos/linhas
#define MAX_PALAVRAS 500    // Número máximo de palavras distintas no vocabulário
#define TAM_PALAVRA 50      // Tamanho máximo de cada palavra
#define TAM_LINHA 256       // Tamanho máximo de cada documento

// ============================================================================
// FUNÇÃO 1: NORMALIZAÇÃO DE TEXTO E REMOÇÃO DE PONTUAÇÃO
// Converte maiúsculas em minúsculas e remove pontuações mantendo os espaços.
// ============================================================================
void removePontuacaoENormaliza(char str[]) {
    int i = 0, j = 0;
    
    while (str[i] != '\0') {
        unsigned char c = (unsigned char)str[i];
        
        // Se for letra ou número, converte para minúscula
        if (isalnum(c)) {
            str[j] = tolower(c);
            j++;
        } 
        // Se for espaço em branco, preserva um único espaço entre palavras
        else if (isspace(c)) {
            if (j > 0 && str[j - 1] != ' ') {
                str[j] = ' ';
                j++;
            }
        }
        // Pontuações (.,!?;: etc.) são ignoradas/removidas
        i++;
    }
    
    // Se a frase terminar com um espaço em branco extra, ajusta o final
    if (j > 0 && str[j - 1] == ' ') {
        j--;
    }
    
    str[j] = '\0'; // Fecha a string tratada
}

// ============================================================================
// FUNÇÃO 2: BUSCA SEQUENCIAL NO VOCABULÁRIO
// Procura a palavra no vocabulário. Retorna o índice (0, 1...) ou -1 se não existir.
// ============================================================================
int buscaPalavra(char vocabulario[][TAM_PALAVRA], int totalPalavras, char palavra[]) {
    for (int k = 0; k < totalPalavras; k++) {
        // strcmp retorna 0 quando duas strings são idênticas
        if (strcmp(vocabulario[k], palavra) == 0) {
            return k; // Palavra encontrada na posição k
        }
    }
    return -1; // Palavra não encontrada (inédita)
}

// ============================================================================
// FUNÇÃO 3: SEPARAÇÃO DE PALAVRAS E ATUALIZAÇÃO DA MATRIZ/VOCABULÁRIO
// Extrai cada palavra do documento e atualiza o vocabulário e as frequências.
// ============================================================================
void processaDocumento(char documento[], int idDoc, 
                       char vocabulario[][TAM_PALAVRA], int &totalPalavras, 
                       int matrizFreq[][MAX_PALAVRAS]) {
    
    char palavraAtual[TAM_PALAVRA]; // Vetor rascunho para montar a palavra
    int j = 0;

    for (int i = 0; documento[i] != '\0'; i++) {
        // Acumula caracteres da palavra
        if (documento[i] != ' ') {
            palavraAtual[j] = documento[i];
            j++;
        } 
        // Encontrou um espaço: a palavra terminou!
        else if (j > 0) {
            palavraAtual[j] = '\0'; // Fecha a string do rascunho

            // Busca se a palavra já existe no vocabulário
            int posicao = buscaPalavra(vocabulario, totalPalavras, palavraAtual);

            if (posicao != -1) {
                // Palavra existente: apenas incrementa a contagem no documento
                matrizFreq[idDoc][posicao]++;
            } else {
                // Palavra nova: adiciona ao vocabulário e inicia com frequência 1
                strcpy(vocabulario[totalPalavras], palavraAtual);
                matrizFreq[idDoc][totalPalavras] = 1;
                totalPalavras++; // Incrementa o contador de palavras do vocabulário
            }

            j = 0; // Reseta o rascunho para a próxima palavra
        }
    }

    // Processa a última palavra do documento (que termina no '\0')
    if (j > 0) {
        palavraAtual[j] = '\0';

        int posicao = buscaPalavra(vocabulario, totalPalavras, palavraAtual);

        if (posicao != -1) {
            matrizFreq[idDoc][posicao]++;
        } else {
            strcpy(vocabulario[totalPalavras], palavraAtual);
            matrizFreq[idDoc][totalPalavras] = 1;
            totalPalavras++;
        }
    }
}

// ============================================================================
// FUNÇÃO 4: EXIBIÇÃO DO VOCABULÁRIO E DA MATRIZ NO TERMINAL
// ============================================================================
void exibeResultados(int totalDocs, char vocabulario[][TAM_PALAVRA], 
                     int totalPalavras, int matrizFreq[][MAX_PALAVRAS]) {
    
    cout << "\n=============================================" << endl;
    cout << "  VOCABULARIO (" << totalPalavras << " palavras unicas)" << endl;
    cout << "=============================================" << endl;
    for (int k = 0; k < totalPalavras; k++) {
        cout << vocabulario[k];
        if (k < totalPalavras - 1) cout << ", ";
    }
    cout << "\n\n=============================================" << endl;
    cout << "  MATRIZ DE FREQUENCIAS (Bag of Words)" << endl;
    cout << "=============================================" << endl;

    for (int i = 0; i < totalDocs; i++) {
        cout << "Documento " << i + 1 << ": ";
        for (int j = 0; j < totalPalavras; j++) {
            cout << matrizFreq[i][j] << " ";
        }
        cout << endl;
    }
    cout << "=============================================\n" << endl;
}

// ============================================================================
// FUNÇÃO MAIN
// ============================================================================
int main() {
    char documentos[MAX_DOCS][TAM_LINHA];
    char vocabulario[MAX_PALAVRAS][TAM_PALAVRA];
    int matrizFreq[MAX_DOCS][MAX_PALAVRAS] = {0}; // Inicializa toda a matriz com 0

    int totalDocs = 0;
    int totalPalavras = 0;

    // 1. Tenta abrir o arquivo de entrada
    ifstream arquivo("documento.txt");
    if (!arquivo.is_open()) {
        cout << "ERRO: Nao foi possivel abrir o arquivo 'documento.txt'." << endl;
        cout << "Verifique se o arquivo esta salvo na mesma pasta do programa." << endl;
        return 1;
    }

    // 2. Lê linha por linha do arquivo
    while (totalDocs < MAX_DOCS && arquivo.getline(documentos[totalDocs], TAM_LINHA)) {
        // Normaliza o texto e remove pontuação
        removePontuacaoENormaliza(documentos[totalDocs]);

        // Processa apenas linhas que contêm texto válido
        if (strlen(documentos[totalDocs]) > 0) {
            processaDocumento(documentos[totalDocs], totalDocs, vocabulario, totalPalavras, matrizFreq);
            totalDocs++;
        }
    }

    arquivo.close();

    if (totalDocs == 0) {
        cout << "Aviso: NENHUM documento valido foi lido do arquivo 'documento.txt'." << endl;
        return 0;
    }

    // 3. Exibe o vocabulário e a matriz gerada no terminal
    exibeResultados(totalDocs, vocabulario, totalPalavras, matrizFreq);

    return 0;
}
