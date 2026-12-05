#include "funcoes.hpp"

void removePontuacaoEColocaMinusculo(char documento[]){
    int tam = strlen(documento);
    for(int i = 0 ; i < tam ; i++){
        if ((documento[i]>=33 and documento[i]<=47) or 
            (documento[i]>=58 and documento[i]<=64) or 
            (documento[i]>=91 and documento[i]<=96) or 
            (documento[i]>=123 and documento[i]<=126)){
            
            for(int j = i ; j < tam ; j++){
                documento[j] = documento[j+1];
            }

            tam--;
            documento[tam] = '\0';
            i--;
        }
    }
    
    for (int i = 0 ; i < tam ; i++){
        if ((documento[i] >= 'A') && (documento[i] <= 'Z')){
            documento[i] += 32;
        }
    }
}

int buscaPalavras(char vocabulario[][TAM_PALAVRA],
                 int totalPalavras,
                 char palavra[]){
    
    for (int i = 0 ; i < totalPalavras ; i++){
        if (strcmp(vocabulario[i], palavra) == 0){
            return i;
        }
    }
    return -1;
}
    

void processaDocumento(char documento[],
                      int idDoc,
                      char vocabulario[][TAM_PALAVRA],
                      int &totalPalavras,
                      int matrizFreq[][MAX_PALAVRAS]){
    
    int j = 0;
    int posicao;
    char palavraAtual[TAM_PALAVRA];
    
    for(int i = 0 ; documento[i] != '\0' ; i++){
        
        if (documento[i] != ' '){
            palavraAtual[j] = documento[i];
            j++;
        } else if (j > 0) {
            palavraAtual[j] = '\0';
            posicao = buscaPalavras(vocabulario, totalPalavras, palavraAtual);
            
            if (posicao != -1){
                matrizFreq[idDoc][posicao]++;
            } else {
                strcpy(vocabulario[totalPalavras], palavraAtual);
                matrizFreq[idDoc][totalPalavras] = 1;
                totalPalavras++;
            }
            j = 0;
        }
    }

    if (j > 0){
        palavraAtual[j] = '\0';
        posicao = buscaPalavras(vocabulario, totalPalavras, palavraAtual);
        
        if (posicao != -1){
            matrizFreq[idDoc][posicao]++;
        } else {
            strcpy(vocabulario[totalPalavras], palavraAtual);
            matrizFreq[idDoc][totalPalavras] = 1;
            totalPalavras++;
        }
    }
}

void exibeResultado(int totalDocs,
                   char vocabulario[][TAM_PALAVRA],
                   int totalPalavras,
                   int matrizFreq[][MAX_PALAVRAS]){

    cout << "\n===============" << endl;
    cout <<   "| VOCABULARIO |" << endl;
    cout <<   "===============" << endl;



    for (int i = 0 ; i < totalPalavras ; i++){
        cout << vocabulario[i];
        if (i < totalPalavras - 1){
            cout << ", ";
        } else {
            cout << "." << endl;
        }
    }  
     
    cout << "\n========================" << endl;
    cout <<   "| MATRIZ DE FREQUENCIA |" << endl;
    cout <<   "========================" << endl;
    for(int i = 0 ; i < totalDocs ; i++){
        cout<< "Documento " << i+1 << ": "; 
        
        for(int j = 0 ; j < totalPalavras ; j++){
            cout << setw(3) << matrizFreq[i][j] << " ";    
    }
    cout << endl;
    }
 
    maiusculo(vocabulario[buscaIdPalavraModa(matrizFreq, totalDocs, totalPalavras)]);
    cout<<    "\n================" << endl;
    cout <<     "| PALAVRA MODA |" << endl; 
    cout<<      "================" << endl;
    cout<< vocabulario[buscaIdPalavraModa(matrizFreq, totalDocs, totalPalavras)];
}

int buscaIdPalavraModa(int matrizFreq[][MAX_PALAVRAS],
                      int totalDocs,
                      int totalPalavras){
    int maior = 0;
    int id;
    for(int i = 0 ; i < totalDocs ; i++){
        for (int j = 0 ; j < totalPalavras ; j++){
            if (matrizFreq[i][j] > maior){
                maior = matrizFreq[i][j];
                id = j;
            }
        }
    }
    return id;
}

void maiusculo(char palavra[]){
    for (int i = 0 ; palavra[i] != '\0' ; i++){
        palavra[i] -= 32;
    }
}
