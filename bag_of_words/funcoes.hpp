#include<iostream>
#include<fstream>
#include<cstring>
#include<cmath>
#include<iomanip>

#define TAM_PALAVRA 46
#define TAM_LINHA 500
#define MAX_PALAVRAS 500
#define MAX_DOCS 200

using namespace std;

void removePontuacaoEColocaMinusculo(char documento[]);

int buscaPalavras(char vocabulario[][TAM_PALAVRA],
                 int totalPalavras,
                 char palavra[]);

void processaDocumento(char documento[],
                      int idDoc,
                      char vocabulario[][TAM_PALAVRA],
                      int &totalPalavras,
                      int matrizFreq[][MAX_PALAVRAS]);

void exibeResultado(int totalDocs,
                   char vocabulario[][TAM_PALAVRA],
                   int totalPalavras,
                   int matrizFreq[][MAX_PALAVRAS]);

int buscaIdPalavraModa(int matrizFreq[][MAX_PALAVRAS],
                      int totalDocs,
                      int totalPalavras);

void maiusculo(char palavra[]);