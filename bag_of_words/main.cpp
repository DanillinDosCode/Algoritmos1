#include "funcoes.hpp"

int main(){
    char linha[TAM_LINHA];
    char vocabulario[MAX_PALAVRAS][TAM_PALAVRA];
    int totalPalavras = 0;
    char palavra[TAM_PALAVRA];
    int idDoc;
    int matrizFreq[MAX_DOCS][MAX_PALAVRAS] = {};
    int totalDocs = 0;
    char nomeArquivo[TAM_LINHA];

    cout << "Qual arquivo deseja acessar? " << endl;
    cin >> nomeArquivo;
    
    ifstream arquivo(nomeArquivo);
    if (!arquivo.is_open()){
        cout << "Erro: Arquivo inexistente" << endl;
        return 1;
    }

    int j = 0;
    while ((totalDocs < MAX_DOCS && arquivo.getline(linha, TAM_LINHA))){
        removePontuacaoEColocaMinusculo(linha);
        
        if (strlen(linha) > 0) {
            processaDocumento(linha, totalDocs, vocabulario, totalPalavras, matrizFreq);
            totalDocs++;
        }  
    }
    arquivo.close();
    
    if (totalDocs == 0){
        cout << "Nenhum texto encontrado em 'documento.txt'." << endl;
    } else {
        exibeResultado(totalDocs, vocabulario, totalPalavras, matrizFreq);
    }
    return 0;
}