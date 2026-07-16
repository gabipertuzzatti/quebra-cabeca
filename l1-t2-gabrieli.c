#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
//preenche vetor 0 a 15
void preenchev(int vetor[16]){
    int i;
for(i=0; i<16; i++){
    vetor[i]=i;
    }

}
// procura n
int verind(int vetor[16], int num){
    int i;
    for(i=0; i<16; i++){
    
        if(vetor[i] == num){
            return i;
        }
    }
     return -1;
}

//recebe o vetor e retorna um bool dizendo se os números estão em ordem.
bool ordem(int vetor[16]){
    int i;
    for(i=0; i<16; i++){
        if(vetor[i] !=i){
            return false;
        }
    }
 return true;
}
//recebe o vetor e troca o 15 com o número que está à esquerda dele.
bool mesquerda(int vetor[16]){
    int i, patual, coluna;
    
    i=verind(vetor, 15);//retorna indice do 15
    if(i==-1){
        return false;
    }
    coluna = i%4;

    if(coluna>0){
        patual=vetor[i];//guarda 15
        vetor[i]= vetor[i-1];//passa valor da esquerda
        vetor[i-1]=patual;//recebe 15
        return true;
        }
        
    return false;
}
//recebe o vetor e troca o 15 com o número que está à direita dele
bool mdireita(int vetor[16]){
    int i, coluna, patual;

    i=verind(vetor, 15);
    if(i==-1){
        return false;
    }
    coluna = i%4;

    if(coluna<3){
    patual=vetor[i];
    vetor[i]= vetor[i+1];
    vetor[i+1]=patual;
    return true;
    }
    
    return false;
}
//recebe o vetor e troca o 15 com o número que está acima dele
bool mcima(int vetor[16]){
    int linha, i, patual;
    
    i=verind(vetor, 15);
    if(i==-1){
        return false;
    }
    linha = i/4;

    if(linha>0){
    patual=vetor[i];
    vetor[i]= vetor[i-4]; //pcima está 4 posições atrás
    vetor[i-4]=patual;
    return true;
    }

    
    return false;
}
//recebe o vetor e troca o 15 com o número que está abaixo dele.
bool mbaixo(int vetor[16]){
    int linha, i, patual;

    i=verind(vetor, 15);
    if(i==-1){
        return false;
    }
            linha = i/4;

        if(linha<3){
            patual=vetor[i];
            vetor[i]= vetor[i+4];
            vetor[i+4]=patual;
            return true;
            }
            
    return false;
}
//recebe o vetor e chama aleatoriamente uma das 4 funções de movimentação acima.
bool faleatorio(int vetor[16]){
    int mov = rand()%4;
    if(mov==0){
        return mesquerda(vetor);
    }
    else if(mov==1){
        return mdireita(vetor);
    }
    else if(mov==2){
        return mcima(vetor);
    }
    else{
        return mbaixo(vetor);
    }
}
//recebe o vetor e o embaralha, chamando diversas vezes a função acima.
void embaralha(int vetor[16]){
    int movimento=0;
    while(movimento<100){
        if (faleatorio(vetor)==true){
            movimento++;
        }
    }
}
//recebe o vetor e um caractere, e chama uma das 4 funções de movimentação
void direcao(int vetor[16], char jogada){
    if(jogada=='w' || jogada=='c'|| jogada =='A'){
        mbaixo(vetor);
    }
    else if(jogada=='a' || jogada=='e' || jogada=='D'){
        mdireita(vetor);
    }
    else if(jogada=='s' || jogada=='b' || jogada=='B'){
        mcima(vetor);
    }
    else if(jogada=='d' || jogada=='C'){
        mesquerda(vetor);
    }
}
//recebe o vetor e uma posição, e move a peça que está nessa posição, se for possível
bool movimento(int vetor[16], int indice){
    int linha, coluna, pvizinho;

    if(indice<0 || indice>15){
        return false;
    }
    
    linha = indice / 4;
   coluna = indice % 4;

    if(coluna>0){//verifica pvizinho esquerda
       pvizinho= linha*4 +(coluna-1);
        if(vetor[pvizinho]==15){
            return mesquerda(vetor);
        }
    }
    if(coluna<3){
        pvizinho= linha*4 +(coluna+1);
        if(vetor[pvizinho]==15){
            return mdireita(vetor);
    }
}
    if(linha>0){
        pvizinho= (linha-1)*4 +coluna;
        if(vetor[pvizinho]==15){
            return mcima(vetor);
    }
}
    if(linha<3){
       pvizinho= (linha+1)*4 +coluna;
        if(vetor[pvizinho]==15){
            return mbaixo(vetor);
    }
}
    return false;
}
//recebe o vetor e desenha a matriz na tela.
void cor_normal() {
    printf("\033[0m");
}

void cor_tabuleiro() {
    printf("\033[45m\033[30m");
}

void cor_peca() {
    printf("\033[46m\033[30m");
}

void cor_vazio() {
    printf("\033[40m");
}

void pula_linha()
{
  printf("\r\n");
}

void limpa_tela()
{
  cor_normal();
  printf("%c[2J", 27); // limpa a tela
  printf("%c[H", 27);  // põe o cursor no início
}

void desenha_borda()
{
  cor_normal();
  printf("%3s", "");
  cor_tabuleiro();
  printf("%32s","");
  cor_normal();
  pula_linha();
}
void imprime_pedaco_linha_v8(int vetor[16], int l, bool com_peca) {
    char desenho[] = "ABCDEFGHIJKLMNO";
    int ind, vet;

    cor_normal();
    printf("%3s", "");
    cor_tabuleiro();
    printf("  ");
    
    for (int c = 0; c < 4; c++) {
        ind= l*4 +c;
        vet= vetor[ind];

        if (vet == 15) {
            cor_vazio();
            printf("       ");
        } else {
            cor_peca();
            printf("   %c   ", com_peca ? desenho[vet] : ' '); 
        }
    }
    cor_tabuleiro();
    printf("  ");
    cor_normal();
    pula_linha();
}

void imprime_linha_v8(int vetor[16], int l) {
    imprime_pedaco_linha_v8(vetor, l, false);
    imprime_pedaco_linha_v8(vetor, l, true);
    imprime_pedaco_linha_v8(vetor, l, false);
}

void imprime_tabuleiro_v8(int vetor[16]) {
    limpa_tela();
    pula_linha();
    desenha_borda();
    for (int linha = 0; linha < 4; linha++) {
        imprime_linha_v8(vetor, linha);
    }
    desenha_borda();
}


int main(){
    int vetor[16];
    char jogada = ' ';
    srand(time(NULL));
    preenchev(vetor);
    embaralha(vetor);
    system("stty raw -echo");
    while(ordem(vetor)==false && jogada!='Q'){
        imprime_tabuleiro_v8(vetor);
        printf("\nUse w,s,d,a ou as teclas para mover ou digite Q para sair: \n");
        scanf("%c", &jogada);
        if (jogada == 'Q'){
            break;
        }
        direcao(vetor, jogada);
    }
       system("stty sane");
    if(ordem(vetor)==true){
        imprime_tabuleiro_v8(vetor);
        printf("\n Parabéns! Você ordenou todas as letras!\n");
    }
    printf("\nJogo finalizado!\n");
    return 0;
}