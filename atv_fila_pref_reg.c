#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>


typedef struct tipo_cliente {
    int senha;
    char nome[100];
    int nrconta;
    int idade;
    struct tipo_cliente *anterior;
} Cliente;


void limparBuffer(){
	int c;
	while((c = getchar()) != '\n' && c != EOF);
}


void iniciar(Cliente **inicio, Cliente **fim){
    *inicio = NULL;
    *fim = NULL;
}


void insere(int senha, char nome[100], int nrconta, Cliente **inicio, Cliente **fim){
    if(*fim == NULL){
        *inicio = (Cliente *) malloc(sizeof(Cliente));
        (*inicio)->anterior = NULL;

        *fim = (Cliente *) malloc(sizeof(Cliente));
        (*fim)->anterior = NULL;

        Cliente *novo;
        novo = (Cliente *) malloc(sizeof(Cliente));
            strcpy(novo->nome, nome);
            novo->nrconta = nrconta;
            novo->senha = senha;
            novo->anterior = NULL;
            (*inicio)->anterior = novo;
            (*fim)->anterior = novo;
    }
    else{
        Cliente *novo;
        novo = (Cliente *) malloc(sizeof(Cliente));
            strcpy(novo->nome, nome);
            novo->nrconta = nrconta;
            novo->senha = senha;
            novo->anterior = NULL;
            (*fim)->anterior->anterior = novo;
            (*fim)->anterior = (*fim)->anterior->anterior;
        }
        printf("%s - Cliente  alocado no final da fila!\n", nome);
}


void imprime(Cliente **inicio){
    printf("\n\n========= FILA REGULAR =========\n");
    Cliente *p = (*inicio);
    p = p->anterior;
    while(p != NULL){
        printf("Senha: %d, Nome: %s\n",p->senha, p->nome);
        p = p->anterior;
    }
    printf("========= FILA REGULAR =========\n");	
}


int remover_elemento(Cliente **inicio, Cliente **fim){

    Cliente *delete = (*inicio)->anterior;

    char nome_del[100];
    strcpy(nome_del, delete->nome);
    int senha_del = delete->senha;

    (*inicio)->anterior = delete->anterior;

    free(delete);
    delete = NULL;

    printf("Cliente chamado: %s, senha: %d\n", nome_del, senha_del);

    if ( (*inicio)->anterior == NULL) {
        iniciar(inicio, fim);
        printf("--- A FILA ESTA VAZIA ---\n");
    }

    return 1;
}


void menu(char *escolha){
    printf("\nDigite o que voce deseja:\ns - Sair do programa\ni - Inserir novo cliente\np - Chamar proximo cliente\nf - Filas\n>>>>>> ");
    scanf(" %c", escolha);
    
    *escolha = tolower((unsigned char)*escolha);
    limparBuffer();
}

int main() { 

    Cliente *inicio_fila_regular;
    Cliente *fim_fila_regular;
    Cliente *inicio_fila_preferencial;
    Cliente *fim_fila_preferencial;
    char opcao, nome[100];
    int senha = 0, nrconta = 0, idade = 0, cont = 0;   

    iniciar(&inicio_fila_regular, &fim_fila_regular);
    iniciar(&inicio_fila_preferencial, &fim_fila_preferencial);

    while (1){
        menu(&opcao);

        switch(opcao){  

            case 's':
                printf("\nSaindo...\n");
                return 0;

            case 'i':
                printf("\n========= INSERIR NOVO CLIENTE =========\n");

                printf("Digite a idade do cliente: ");
                scanf(" %d", &idade);
                limparBuffer();

                printf("Digite a senha do cliente: ");
                scanf(" %d", &senha);
                limparBuffer();
                
                printf("Digite o nome do Cliente: ");
                fgets(nome, sizeof(nome), stdin);

                printf("Digite o numero da conta do cliente: ");
                scanf(" %d", &nrconta);
                limparBuffer();

                if(idade > 60){
                    insere(senha, nome, nrconta, &inicio_fila_preferencial, &fim_fila_preferencial);
                }else{
                    insere(senha, nome, nrconta, &inicio_fila_regular, &fim_fila_regular);
                }
                break;


            case 'p':
                printf("\n========= PROXIMO CLIENTE =========\n");
                    if (inicio_fila_preferencial == NULL || inicio_fila_preferencial->anterior == NULL) {
                    printf("Nao ha clientes na fila.\n");
                    break;
                }else if (inicio_fila_regular == NULL || inicio_fila_regular->anterior == NULL) {
                    printf("Nao ha clientes na fila.\n");
                    break;
                }
                cont++;
                if (cont % 2 != 0) {
                    remover_elemento(&inicio_fila_preferencial, &fim_fila_preferencial);
                } else {
                    remover_elemento(&inicio_fila_regular, &fim_fila_regular);
                }
                break;
            
            case 'f':
                imprime(&inicio_fila_preferencial);
                imprime(&inicio_fila_regular);
                break;

            default:
                printf("\nOpção invalida tente novamente\n");
                break;
            }
        }    
    return 0;
}