/* Uma loja pretende simular um dia de suas vendas.
Sabe-se que os preços dos produtos vendidos nesta loja
variam de R$5,00 a R$100,00 e que cada cliente compra
apenas um produto.
O número e o preço de cada produto, o número de
clientes e os produtos comprados pelos clientes devem
ser gerados aleatoriamente. */

#include <stdio.h>
#include <stdlib.h> // numeros aleatorios
#include <time.h>   // funcao time

// define o maximo de produtos e cliente ordenados pelo professor
#define PRODUTOS 200 // maximo de produtos
#define CLIENTES 50  // maximo de clientes

/*
 * funcao auxiliar para gerar um numero aleatorio
 * retorna um numero inteiro no intervalo 0 a n-1
 */
int gerar_aleatorio(int n) {
    return rand() % n;
}


/*
 funcao para executar a simulacao:
 recebe o numero de produtos e clientes como parametros.
 */
void executar_simulacao(int numprodts, int numclientes) {
    
    // declarando as variaveis para usar na simulacao ->
    int i, p;
    float preco[PRODUTOS];
    int compra[CLIENTES];
    float total_vendas = 0.0;
    
    // laço pra gerar o preço de cada produto
    for (i = 0; i < numprodts; i++) {
        p = 5 + gerar_aleatorio(96); // diz que o preço deve ser entre 5 e 100 reais
        preco[i] = p;
    }

    // laço para gerar a compra de cada cliente da loja
    for (i = 0; i < numclientes; i++) {
        compra[i] = gerar_aleatorio(numprodts);
    }

    // exibe a tabela final contendo as informacoes de toda a simulacao
    printf("\nSimulacao para:\n");
    printf("%d produtos\n", numprodts);
    printf("%d clientes\n\n", numclientes);

    printf("Cliente\t\tProduto\t\tValor (R$)\n");
    printf("--------------------------------------------------\n");

    for (i = 0; i < numclientes; i++) {
        int produto_comprado_indice = compra[i];
        float valor_do_produto = preco[produto_comprado_indice];
        
        printf("%d\t\t%d\t\t%.2f\n", i, produto_comprado_indice, valor_do_produto);
        
        total_vendas = total_vendas + valor_do_produto;
    }
    
    printf("--------------------------------------------------\n");
    printf("TOTAL DE VENDAS\t\t\t%.2f\n", total_vendas);
}



int main() {
    
    int numprodts;   // numero de produtos
    int numclientes; // numero de clientes
    int opcao;       // opcao escolhida pelo user no switch case
    
    // gerador de numeros aleatorios igual ao do professor
    srand((unsigned) time(NULL));
    
    // menu switch case para o user escolher como o programa deve seguir
    do {
        printf("\n-=- Simulador de Vendas da Loja -=-\n");
        printf("Escolha uma opcao:\n\n");
        printf("1 - Iniciar simulacao (Modo Manual)\n");
        printf("2 - Iniciar simulacao (Modo Automatico)\n");
        printf("3 - Sobre o programa\n");
        printf("0 - Sair\n");
        printf("\nDigite sua opcao: ");
        
        scanf("%d", &opcao);
        
        // limpa o buffer de entrada
        while (getchar() != '\n'); 
        
        // caso opcao do user = x, faça Y.
        switch (opcao) {
            
            case 1: // manual
                printf("\n--- Modo Manual Selecionado ---\n\n");
                
                printf("Digite o numero de produtos (max: %d): ", PRODUTOS);
                scanf("%d", &numprodts);
                
                printf("Digite o numero de clientes (max: %d): ", CLIENTES);
                scanf("%d", &numclientes);
                
                // limpa o buffer de entrada (dos dois scanf acima)
                while (getchar() != '\n'); 
                
                // garante que o usuario escolha uma opcao valida
                if (numprodts > PRODUTOS || numprodts < 1) {
                    printf("Numero de produtos invalido. Usando %d.\n", PRODUTOS);
                    numprodts = PRODUTOS;
                }
                if (numclientes > CLIENTES || numclientes < 1) {
                    printf("Numero de clientes invalido. Usando %d.\n", CLIENTES);
                    numclientes = CLIENTES;
                }
                
                // chama a funcao que simula
                executar_simulacao(numprodts, numclientes);
                break; 

            case 2: // modo automatioo
                printf("\n-=- Modo Automatico Selecionado -=-\n\n");
                
                numprodts = 1 + gerar_aleatorio(PRODUTOS);
                numclientes = 1 + gerar_aleatorio(CLIENTES);
                
                printf("Gerando simulacao com %d produtos e %d clientes...\n", numprodts, numclientes);
                
                //  chama a funcao que faz a simulacao
                executar_simulacao(numprodts, numclientes);
                break;
            
            case 3: // informacos sobre o programa
                printf("\n-=- Sobre o Programa -=-\n\n");
                printf("Trabalho N2 - Disciplina de Algoritmos\n");
                printf("Curso: Sistemas da Informacao\n");
                printf("Professor: Alessandro Joao Brassanini\n");
                printf("Aluno: Victor da Silva Goncalves\n\n");
                printf("Descricao: O programa simula um dia de vendas de uma loja ficticia.\n");
                printf("O usuario pode escolher entre inserir o numero de produtos/clientes\n");
                printf("ou entao gerar todos os dados aleatoriamente.\n");
                break;
                
            case 0: // opcao para sair do programa
                printf("\nSaindo do programa...\n");
                break;
                
            default: // diz ao user que a opcao selecionada nao existe
                printf("\nOpcao invalida! Tente novamente.\n");
                break;
        }
        
        // pausa para o user ler a tela antes de voltar para o menu
        if (opcao != 0) {
            printf("\n\nPressione Enter para voltar ao menu.");
            getchar();
        }
        
    } while (opcao != 0); // faz o laço continuar ate o user querer sair do programa
    
    return 0;
}
