#include<iostream>
#include<cmath>
#include<iomanip>
#include<fstream>
#include<cstring>

#define TAM 100

using namespace std;

struct palavra{
        char palavraString[46];
};

void leMatriz(char matriz[TAM][TAM]){
    for (int i = 0 ; i < TAM ; i++ ){
        for (int j = 0 ; j < TAM ; j++ ){
        cin.get(matriz[i][j]);
        }
    }
}

void imprimeMatrizString(char matriz[TAM][TAM], int totalLinhas){
    for (int i = 0 ; i < totalLinhas ; i++ ){
        for ( int j = 0 ; matriz[i][j] != '\0' ; j++ ){
            cout << matriz[i][j];
        }
        cout << endl;
    }
}

void imprimeString(char string[46]){
    for(int i = 0 ; string[i] != '\0' ; i++){
        cout<<string[i];
    }
}

void inverteString(char string[46]){
    char aux;
    int tam = strlen(string);
    int j = tam-1;
    
    for(int i = 0 ; i < j ; i++){
        aux = string[i];
        string[i] = string[j];
        string[j] = aux;
        j--;
    }
            //return;
}

void letrasMinusculas(char matriz[TAM][TAM]){
    for (int i = 0 ; i < TAM ; i++ ){
        for (int j = 0 ; j < TAM ; j++ ){
            if (matriz[i][j]>='A' || matriz[i][j]<='Z'){
                matriz[i][j] = matriz[i][j]+32;
            }
        }
    }
}

//Remove pontuação
void removePontuacao(char doc[TAM][TAM]){
    int tamtot = TAM*TAM;
    for (int i = 0 ; i < TAM ; i++ ){
        for (int j = 0 ; j < TAM ; j++ ){
            if ((doc[i][j]>=33 and doc[i][j]<=47) or 
               (doc[i][j]>=54 and doc[i][j]<=64) or 
               (doc[i][j]>=91 and doc[i][j]<=96) or 
               (doc[i][j]>=123 and doc[i][j]<=126)){
                
                for (int k = i * TAM + j ; k < tamtot - 1 ; k++){
                    int linAtual = k / TAM;
                    int colAtual = k % TAM;
                    int linProx = (k + 1) / TAM;
                    int colProx = (k + 1) % TAM;

                    doc[linAtual][colAtual] = doc [linProx][colProx];
                    
                }
                doc[TAM-1][TAM-1] = ' ';
                j--; 

            }
        }
    }
}

void separaPalavras(char linha[TAM], char vocabulario[TAM][TAM]){
    char palavraAtual[TAM];
    int j = 0;
    int contador = 0;
    bool existencia;

    for (int i = 0 ; linha[i] != '\0' ; i++){
        if (linha[i] != ' '){
            palavraAtual[j] = linha[i];
            j++;
        } else if (j > 0){
            palavraAtual[j] = '\0';

            
            //aparentemente aq ja busca vocabulario dps
            
            for(int k = 0; k <= contador ; k++){
                if ((strcmp(vocabulario[k], palavraAtual)) == 0){
                    existencia = true;
                    break;
                }
            }
                
            if (!existencia){
            strcpy(vocabulario[contador], palavraAtual);
                    contador++;
                    vocabulario[contador][0] = '\0';
                }
                
                for (int g = 0 ; g < contador ; g++){
                    cout << vocabulario[g] << ' ';
                }
            
            for (int g = 0 ; g < contador+1 ; g++){
                cout << vocabulario[g]<< ' ';
            }
            
            
            cout << "Palavra extraída: " << palavraAtual << endl;
            
            
            j = 0;
        }
        
    }
    if (j > 0){
        palavraAtual[j] = '\0';
        cout << "Palavra extraída: " << palavraAtual << endl;
    }
}
   
void guardaNoVocabulario(char vetor[TAM], char matriz[TAM][TAM]){
    
}
    

int main(){

    char palavra[46];
    int tam;
    char matriz[TAM][TAM];
    char vocabulario[TAM][TAM];
    
    //INTOCÁVEL!!!! Tranfere todo o documento pra uma matriz só
    ifstream arquivo ("documento.txt");
    if (!arquivo.is_open()){
        cout << "Erro: Não foi possível abrir o arquivo" << endl;
        return 1;
    }

    char linha[TAM];
    int i = 0;
    int j = 0;
    int totalDocs;
    while ((matriz[i] != '\0' && arquivo.getline(matriz[i], TAM))){
        
        //separaPalavras(matriz[i], vocabulario);
        
        

        i++;
    }
    totalDocs = i;
    cout << "Documentos lidos: " << totalDocs << endl;
    arquivo.close();
    //FIM DO INTOCAVELMENTO



    imprimeMatrizString(matriz, totalDocs);
}

