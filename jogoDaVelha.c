#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// ==========================================
// PROTÓTIPOS DAS FUNÇÕES
// ==========================================
int inicio();
int modoJogo();
void mostrar_jogo(char jogo[3][3], int rodada);
int partida(int primeiro, int modo, int *p1, int *p2);
void placar(int p1, int p2);
void reiniciar(char jogo[3][3]);
void jogada(char jogo[3][3], int player);
void jogadaComputador(char jogo[3][3]);
int checkWinner(char jogo[3][3]);
int checkBoard(char jogo[3][3]);
int checkValid(char jogo[3][3], int c, int l);
void updateGame(char jogo[3][3], int c, int l, int player);
void executarJogo(); 

// ==========================================
// FUNÇÃO MAIN (ORQUESTRADORA)
// ==========================================
int main(){
    srand(time(NULL));

    printf("\t\t# JOGO DA VELHA #\n\n");

    executarJogo(); 

    return 0;
}

// ==========================================
// LÓGICA DO FLUXO PRINCIPAL
// ==========================================
void executarJogo(){
    // Variáveis do placar movidas para cá (Locais e protegidas)
    int p1 = 0;
    int p2 = 0;
    
    int modo = modoJogo();

    printf("\nEscolha o modo:\n");
    printf("1 - Jogo único\n");
    printf("2 - Campeonato (Melhor de 3)\n");

    int escolha = inicio();

    // JOGO ÚNICO
    if(escolha == 1){
        partida(1, modo, &p1, &p2);
    }
    // CAMPEONATO
    else{
        int primeiro = 1;

        while(p1 < 2 && p2 < 2){
            printf("\n\n===== NOVA PARTIDA =====\n");
            
            if(modo == 1)
                printf("Jogador %d começa!\n", primeiro);
            else{
                if(primeiro == 1)
                    printf("Jogador começa!\n");
                else
                    printf("Computador começa!\n");
            }

            // Passamos o endereço de p1 e p2 para a partida poder computar os pontos
            partida(primeiro, modo, &p1, &p2);
                
            placar(p1, p2);

            // ALTERNA QUEM COMEÇA O PRÓXIMO JOGO
            if(primeiro == 1)
                primeiro = 2;
            else
                primeiro = 1;
        }

        printf("\n\n===== CAMPEÃO =====\n");
        if(modo == 1){
            if(p1 > p2)
                printf("JOGADOR 1 VENCEU O CAMPEONATO!\n");
            else
                printf("JOGADOR 2 VENCEU O CAMPEONATO!\n");
        }
        else{
            if(p1 > p2)
                printf("VOCÊ VENCEU O CAMPEONATO!\n");
            else
                printf("O COMPUTADOR VENCEU O CAMPEONATO!\n");
        }
    }
}

// ==========================================
// IMPLEMENTAÇÃO DAS OUTRAS FUNÇÕES
// ==========================================

int modoJogo(){
    int op;
    printf("Escolha o tipo de jogo:\n");
    printf("1 - Jogador vs Jogador\n");
    printf("2 - Jogador vs Computador\n");
    while(1){
        printf("Opção: ");
        scanf("%d", &op);
        if(op == 1 || op == 2)
            return op;
        printf("\n\tOpção inválida!\n\n");
    }
}

int inicio(){
    int op;
    while(1){
        printf("Opção: ");
        scanf("%d", &op);
        if(op == 1 || op == 2)
            return op;
        printf("\n\tOpção inválida!\n\n");
    }
}

void placar(int p1, int p2){
    printf("\n\n\t=== PLACAR ===\n");
    printf("P1: %d X P2: %d\n", p1, p2);
}

int checkWinner(char jogo[3][3]){
    // LINHAS
    for(int i = 0; i < 3; i++){
        if(jogo[i][0] == jogo[i][1] &&
           jogo[i][1] == jogo[i][2] &&
           jogo[i][0] != ' ')
        {
            return 1;
        }
    }
    // COLUNAS
    for(int i = 0; i < 3; i++){
        if(jogo[0][i] == jogo[1][i] &&
           jogo[1][i] == jogo[2][i] &&
           jogo[0][i] != ' ')
        {
            return 1;
        }
    }
    // DIAGONAL PRINCIPAL
    if(jogo[0][0] == jogo[1][1] &&
       jogo[1][1] == jogo[2][2] &&
       jogo[0][0] != ' ')
    {
        return 1;
    }
    // DIAGONAL SECUNDÁRIA
    if(jogo[0][2] == jogo[1][1] &&
       jogo[1][1] == jogo[2][0] &&
       jogo[0][2] != ' ')
    {
        return 1;
    }
    return 0;
}

int checkBoard(char jogo[3][3]){
    for(int i = 0; i < 3; i++){
        for(int j = 0; j < 3; j++){
            if(jogo[i][j] == ' ')
                return 1;
        }
    }
    return 0;
}

void updateGame(char jogo[3][3], int c, int l, int player){
    if(player == 1)
        jogo[l][c] = 'X';
    else
        jogo[l][c] = 'O';
}

int checkValid(char jogo[3][3], int c, int l){
    if(c < 0 || c > 2 || l < 0 || l > 2)
        return 0;
    if(jogo[l][c] == ' ')
        return 1;
    return 0;
}

void jogada(char jogo[3][3], int player){
    int col, lin;
    while(1){
        printf("\nJOGADOR %d\n", player);
        printf("C: ");
        scanf("%d", &col);
        printf("L: ");
        scanf("%d", &lin);
        if(checkValid(jogo, col - 1, lin - 1)){
            updateGame(jogo, col - 1, lin - 1, player);
            break;
        }
        else{
            printf("\n\tJogada inválida!\n");
        }
    }
}

void jogadaComputador(char jogo[3][3]){
    int col = -1, lin = -1;
    int encontrouBloqueio = 0;

    printf("\nCOMPUTADOR PENSANDO...\n");

    // 1. TESTAR BLOQUEIO NAS LINHAS
    for(int i = 0; i < 3; i++){
        // Caso: X X _
        if(jogo[i][0] == 'X' && jogo[i][1] == 'X' && jogo[i][2] == ' '){ lin = i; col = 2; encontrouBloqueio = 1; break; }
        // Caso: X _ X
        if(jogo[i][0] == 'X' && jogo[i][2] == 'X' && jogo[i][1] == ' '){ lin = i; col = 1; encontrouBloqueio = 1; break; }
        // Caso: _ X X
        if(jogo[i][1] == 'X' && jogo[i][2] == 'X' && jogo[i][0] == ' '){ lin = i; col = 0; encontrouBloqueio = 1; break; }
    }

    // 2. TESTAR BLOQUEIO NAS COLUNAS (se ainda não achou nas linhas)
    if(!encontrouBloqueio){
        for(int j = 0; j < 3; j++){
            // Caso vertical superior/meio ocupados
            if(jogo[0][j] == 'X' && jogo[1][j] == 'X' && jogo[2][j] == ' '){ lin = 2; col = j; encontrouBloqueio = 1; break; }
            // Caso vertical superior/inferior ocupados
            if(jogo[0][j] == 'X' && jogo[2][j] == 'X' && jogo[1][j] == ' '){ lin = 1; col = j; encontrouBloqueio = 1; break; }
            // Caso vertical meio/inferior ocupados
            if(jogo[1][j] == 'X' && jogo[2][j] == 'X' && jogo[0][j] == ' '){ lin = 0; col = j; encontrouBloqueio = 1; break; }
        }
    }

    // 3. TESTAR BLOQUEIO NA DIAGONAL PRINCIPAL
    if(!encontrouBloqueio){
        if(jogo[0][0] == 'X' && jogo[1][1] == 'X' && jogo[2][2] == ' '){ lin = 2; col = 2; encontrouBloqueio = 1; }
        else if(jogo[0][0] == 'X' && jogo[2][2] == 'X' && jogo[1][1] == ' '){ lin = 1; col = 1; encontrouBloqueio = 1; }
        else if(jogo[1][1] == 'X' && jogo[2][2] == 'X' && jogo[0][0] == ' '){ lin = 0; col = 0; encontrouBloqueio = 1; }
    }

    // 4. TESTAR BLOQUEIO NA DIAGONAL SECUNDÁRIA
    if(!encontrouBloqueio){
        if(jogo[0][2] == 'X' && jogo[1][1] == 'X' && jogo[2][0] == ' '){ lin = 2; col = 0; encontrouBloqueio = 1; }
        else if(jogo[0][2] == 'X' && jogo[2][0] == 'X' && jogo[1][1] == ' '){ lin = 1; col = 1; encontrouBloqueio = 1; }
        else if(jogo[1][1] == 'X' && jogo[2][0] == 'X' && jogo[0][2] == ' '){ lin = 0; col = 2; encontrouBloqueio = 1; }
    }

    // 5. SE NÃO PRECISOU BLOQUEAR, JOGA ALEATÓRIO (COMPORTAMENTO PADRÃO)
    if(!encontrouBloqueio){
        do{
            col = rand() % 3;
            lin = rand() % 3;
        }while(!checkValid(jogo, col, lin));
    }

    printf("\nCOMPUTADOR JOGOU:\n");
    printf("C: %d\n", col + 1);
    printf("L: %d\n", lin + 1);
    updateGame(jogo, col, lin, 2);
}

int partida(int primeiro, int modo, int *score1, int *score2){
    char jogo[3][3]; 
    int rodada = 1;  
    
    reiniciar(jogo);
    mostrar_jogo(jogo, rodada);
    int turno = primeiro;
    
    while(checkBoard(jogo)){
        // PvP
        if(modo == 1){
            jogada(jogo, turno);
        }
        // PvCPU
        else{
            if(turno == 1)
                jogada(jogo, 1);
            else
                jogadaComputador(jogo);
        }

        rodada++;
        mostrar_jogo(jogo, rodada);

        if(checkWinner(jogo)){
            if(modo == 1){
                printf("\nJOGADOR %d VENCEU!\n", turno);
            } else {
                if(turno == 1)
                    printf("\nVOCÊ VENCEU!\n");
                else
                    printf("\nCOMPUTADOR VENCEU!\n");
            }
            
            // Computa os pontos alterando diretamente a variável da função executarJogo()
            if(turno == 1) 
                (*score1)++;
            else if(turno == 2) 
                (*score2)++;

            return turno;
        }

        // ALTERNA O TURNO
        if(turno == 1)
            turno = 2;
        else
            turno = 1;
    }
    printf("\nEMPATE!\n");
    return -1;
}

void reiniciar(char jogo[3][3]){
    for(int i = 0; i < 3; i++){
        for(int j = 0; j < 3; j++){
            jogo[i][j] = ' ';
        }
    }
}

void mostrar_jogo(char jogo[3][3], int rodada){
    printf("\n\n   RODADA %d\n", rodada);
    printf("\n   1   2   3\n");
    printf("1  %c | %c | %c \n", jogo[0][0], jogo[0][1], jogo[0][2]);
    printf("  ---|---|---\n");
    printf("2  %c | %c | %c \n", jogo[1][0], jogo[1][1], jogo[1][2]);
    printf("  ---|---|---\n");
    printf("3  %c | %c | %c \n", jogo[2][0], jogo[2][1], jogo[2][2]);
}
