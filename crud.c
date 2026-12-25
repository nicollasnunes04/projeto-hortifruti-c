#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARQUIVO "frutas.txt"
#define TAM_NOME 30

typedef struct
{
    int id;
    char nome[TAM_NOME];
    int estoque;
    float preco;
} Fruta;

void cadastrarFruta (void);
void listarFrutas (void);
void atualizarFruta (void);
void removerFruta (void);
int gerarProximoCod (void);
void limparCacheEntrada (void);
void pausar (void);

int main ()
{
    int opcoes;

    do { 
    printf("\n===== HORTIFRUT - FRUTAS TROPICAIS =====\n");
    printf("1. Cadastrar frutas\n");
    printf("2. Listar frutas\n");
    printf("3. Atualizar fruta\n");
    printf("4. Remover fruta\n");
    printf("0. Sair\n");
    printf("Escolha uma opcao:");
    scanf("%d" , &opcoes);
    limparCacheEntrada();

    switch (opcoes) {
        case 1: cadastrarFruta();
        break;
        case 2: listarFrutas();
        break;
        case 3: atualizarFruta();
        break;
        case 4: removerFruta();
        break;
        case 0: printf("Saindo...\n"); 
        break;
        default: printf("Opcao Invalida!\n");
    }

} while (opcoes != 0);

    return 0;

}


void limparCacheEntrada (void)
{
    int c;
    while ((c = getchar()) != '\n' && c !=EOF);
}

void pausar()
{
    printf("\nPresseione ENTER para continuar...");
    getchar();
}

void cadastrarFruta (void)
{

    FILE *arquivo = fopen (ARQUIVO, "a");

    if  (arquivo == NULL) 
    {
    printf ("Erro ao abrir o arquivo.\n");

    return;

    }

    Fruta f;

    f.id = gerarProximoCod();

    printf("\n--- Cadastro de Fruta ---\n");
    printf("Nome (ex: Manga, Abacaxi, Pitaia...): ");
    scanf("%29s", f.nome);
    while(getchar() != '\n');

    printf("Preco: R$ ");
    scanf("%f", &f.preco);
    while(getchar() != '\n');

    printf("Estoque: ");
    scanf("%d", &f.estoque);
    while(getchar() != '\n');

    fprintf(arquivo, "%d, %s, %d, %.2f\n", f.id, f.nome, f.estoque, f.preco);

    fclose(arquivo);

    printf("\n%d, %s, %d, %.2f\n", f.id, f.nome, f.estoque, f.preco);
    printf("\nFruta '%s' cadastrada com sucesso! (id %d) \n", f.nome, f.id);
    pausar();
}

int gerarProximoCod(void)
{
    FILE *arquivo = fopen(ARQUIVO, "r");

    if (arquivo == NULL)
    {
        return 1;
    }

    Fruta f;
    int maiorCodigo = 0;

    while (fscanf(arquivo, "%d, %29[^,], %d, %f",
                  &f.id,
                  f.nome,
                  &f.estoque,
                  &f.preco) == 4)
    {
        if (f.id > maiorCodigo)
        {
            maiorCodigo = f.id;
        }
    }

    fclose(arquivo);

    return maiorCodigo + 1;
}

void listarFrutas (void) {
    FILE *arquivo = fopen (ARQUIVO, "r");
    
    if (arquivo == NULL)
    {
        printf("\nNenhuma fruta cadastrada no momento.\n");
        return;
    }

    int encontrou = 0;

    printf("\n%-5s %-20s %-12s %-10s\n", "ID", "Nome", "Preco", "Estoque");
    printf("=======================================================\n");

    Fruta f;

while (fscanf(arquivo, "%d, %29[^,], %d, %f",
              &f.id,
              f.nome,
              &f.estoque,
              &f.preco) == 4)
{
    printf("%-5d %-20s R$ %-10.2f %-10d\n",
           f.id,
           f.nome,
           f.preco,
           f.estoque);

    encontrou = 1;
}

    if (!encontrou)
    {
        printf("Nenhuma fruta cadastrada no momento.\n");
    }
    
    fclose(arquivo);
    pausar();

}

void atualizarFruta()
{
    FILE *arquivo = fopen(ARQUIVO, "r");

    if (arquivo == NULL)
    {
        printf("\nNenhuma fruta cadastrada.\n");
        pausar();
        return;
    }

    FILE *temp = fopen("temp.txt", "w");

    if (temp == NULL)
    {
        printf("\nErro ao criar arquivo temporario.\n");
        fclose(arquivo);
        return;
    }

    int idBusca;
    printf("\nDigite o ID da fruta que deseja atualizar: ");
    scanf("%d", &idBusca);
    limparCacheEntrada();

    Fruta f;
    int achou = 0;

    while (fscanf(arquivo, "%d, %29[^,], %d, %f",
                  &f.id,
                  f.nome,
                  &f.estoque,
                  &f.preco) == 4)
    {
        if (f.id == idBusca)
        {
            achou = 1;

            printf("\nFruta encontrada: %s\n", f.nome);

            printf("Novo preco (atual R$ %.2f): ", f.preco);
            scanf("%f", &f.preco);
            limparCacheEntrada();

            printf("Novo estoque (atual %d): ", f.estoque);
            scanf("%d", &f.estoque);
            limparCacheEntrada();

            printf("\nFruta atualizada com sucesso!\n");
        }

        fprintf(temp, "%d, %s, %d, %.2f\n",
                f.id,
                f.nome,
                f.estoque,
                f.preco);
    }

    fclose(arquivo);
    fclose(temp);

    remove(ARQUIVO);
    rename("temp.txt", ARQUIVO);

    if (!achou)
    {
        printf("\nID nao encontrado.\n");
    }

    pausar();
}

void removerFruta(void)
{
    FILE *arquivo = fopen(ARQUIVO, "r");

    if (arquivo == NULL)
    {
        printf("\nNenhuma fruta cadastrada ainda.\n");
        pausar();
        return;
    }

    FILE *temp = fopen("temp.txt", "w");

    if (temp == NULL)
    {
        printf("Erro ao criar arquivo temporario.\n");
        fclose(arquivo);
        return;
    }

    int idBusca;

    printf("\nDigite o ID da fruta que deseja remover: ");
    scanf("%d", &idBusca);
    limparCacheEntrada();

    Fruta f;

    int achou = 0;

    while (fscanf(arquivo, "%d, %29[^,], %d, %f",
                  &f.id,
                  f.nome,
                  &f.estoque,
                  &f.preco) == 4)
    {
        if (f.id == idBusca)
        {
            achou = 1;
            printf("\nFruta '%s' removida com sucesso!\n", f.nome);
            continue;
        }

        fprintf(temp, "%d, %s, %d, %.2f\n",
                f.id,
                f.nome,
                f.estoque,
                f.preco);
    }

    fclose(arquivo);
    fclose(temp);

    remove(ARQUIVO);
    rename("temp.txt", ARQUIVO);

    if (!achou)
    {
        printf("\nID nao encontrado.\n");
    }

    pausar();
}