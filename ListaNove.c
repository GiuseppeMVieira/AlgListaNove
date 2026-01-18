#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

// Função auxiliar para limpar o buffer de entrada
void limpar_buffer_entrada() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

// Função auxiliar para ler string com fgets e remover o newline
void ler_string(char* str, int max_len) {
    if (fgets(str, max_len, stdin) != NULL) {
        str[strcspn(str, "\n")] = 0;
    }
}

// Função para gerar um número aleatório entre min e max (inclusivo)
int rand_range(int min, int max) {
    return (rand() % (max - min + 1)) + min;
}

// EXERCÍCIO 1: AGENDA DE TELEFONES

// Definição das constantes
#define MAX_PESSOAS 100
#define MAX_STRING 50

// a) Definição das estruturas
typedef struct {
    int dia;
    int mes;
    int ano;
} Data_Ex1;

typedef struct {
    int ddd;
    char numero[10];
} Telefone_Ex1;

typedef struct {
    char rua[MAX_STRING];
    char numero[10];
    char complemento[MAX_STRING];
    char bairro[MAX_STRING];
    char cep[10];
    char cidade[MAX_STRING];
    char estado[3];
    char pais[MAX_STRING];
} Endereco_Ex1;

typedef struct {
    char nome[MAX_STRING];
    char email[MAX_STRING];
    Endereco_Ex1 endereco;
    Telefone_Ex1 telefone;
    Data_Ex1 aniversario;
} Pessoa_Ex1;

// Estrutura para gerenciar a agenda
typedef struct {
    Pessoa_Ex1 pessoas[MAX_PESSOAS]; // b) Variável agenda (vetor)
    int total;
} Agenda_Ex1;

// Protótipos das funções do Ex1
void inicializa_agenda_ex1(Agenda_Ex1* agenda);
void imprime_pessoa_ex1(const Pessoa_Ex1* p, int detalhado);
void imprime_agenda_ex1(const Agenda_Ex1* agenda, int opcao);
void insere_pessoa_ex1(Agenda_Ex1* agenda, const Pessoa_Ex1* nova_pessoa);
void retira_pessoa_ex1(Agenda_Ex1* agenda, const char* nome);
void busca_por_primeiro_nome_ex1(const Agenda_Ex1* agenda, const char* nome);
void busca_por_mes_de_aniversario_ex1(const Agenda_Ex1* agenda, int mes);
void busca_por_dia_e_mes_de_aniversario_ex1(const Agenda_Ex1* agenda, int dia, int mes);
Pessoa_Ex1 ler_nova_pessoa_ex1();
void menu_principal_ex1(Agenda_Ex1* agenda);

// Implementações do Ex1
void inicializa_agenda_ex1(Agenda_Ex1* agenda) { agenda->total = 0; }

void imprime_pessoa_ex1(const Pessoa_Ex1* p, int detalhado) {
    printf("----------------------------------------\n");
    printf("Nome: %s\n", p->nome);
    printf("Telefone: (%d) %s\n", p->telefone.ddd, p->telefone.numero);
    printf("E-mail: %s\n", p->email);

    if (detalhado) {
        printf("Aniversário: %02d/%02d/%d\n", p->aniversario.dia, p->aniversario.mes, p->aniversario.ano);
        printf("Endereço:\n");
        printf("  Rua: %s, %s\n", p->endereco.rua, p->endereco.numero);
        if (strlen(p->endereco.complemento) > 0) {
            printf("  Complemento: %s\n", p->endereco.complemento);
        }
        printf("  Bairro: %s\n", p->endereco.bairro);
        printf("  CEP: %s\n", p->endereco.cep);
        printf("  Cidade/Estado/País: %s/%s/%s\n", p->endereco.cidade, p->endereco.estado, p->endereco.pais);
    }
    printf("----------------------------------------\n");
}

void imprime_agenda_ex1(const Agenda_Ex1* agenda, int opcao) {
    if (agenda->total == 0) {
        printf("A agenda está vazia.\n");
        return;
    }
    printf("\n======== LISTA DE PESSOAS NA AGENDA (%d total) ========\n", agenda->total);
    for (int i = 0; i < agenda->total; i++) {
        printf("--- Pessoa %d ---\n", i + 1);
        imprime_pessoa_ex1(&agenda->pessoas[i], opcao == 2);
    }
    printf("======================================================\n");
}

void insere_pessoa_ex1(Agenda_Ex1* agenda, const Pessoa_Ex1* nova_pessoa) {
    if (agenda->total >= MAX_PESSOAS) {
        printf("Erro: Agenda cheia. Não foi possível inserir %s.\n", nova_pessoa->nome);
        return;
    }
    int i = agenda->total - 1;
    while (i >= 0 && strcmp(nova_pessoa->nome, agenda->pessoas[i].nome) < 0) {
        agenda->pessoas[i + 1] = agenda->pessoas[i];
        i--;
    }
    agenda->pessoas[i + 1] = *nova_pessoa;
    agenda->total++;
    printf("Pessoa %s inserida com sucesso.\n", nova_pessoa->nome);
}

void retira_pessoa_ex1(Agenda_Ex1* agenda, const char* nome) {
    int removidos = 0;
    int i = 0;
    while (i < agenda->total) {
        if (strcmp(agenda->pessoas[i].nome, nome) == 0) {
            printf("Removendo: %s\n", agenda->pessoas[i].nome);
            for (int j = i; j < agenda->total - 1; j++) {
                agenda->pessoas[j] = agenda->pessoas[j + 1];
            }
            agenda->total--;
            removidos++;
        }
        else {
            i++;
        }
    }
    if (removidos > 0) {
        printf("%d registro(s) com o nome '%s' removido(s) com sucesso.\n", removidos, nome);
    }
    else {
        printf("Nenhum registro encontrado com o nome '%s'.\n", nome);
    }
}

void busca_por_primeiro_nome_ex1(const Agenda_Ex1* agenda, const char* nome) {
    int encontrados = 0;
    printf("\n--- Busca por Nome: '%s' ---\n", nome);
    for (int i = 0; i < agenda->total; i++) {
        if (strcmp(agenda->pessoas[i].nome, nome) == 0) {
            imprime_pessoa_ex1(&agenda->pessoas[i], 1);
            encontrados++;
        }
    }
    if (encontrados == 0) {
        printf("Nenhuma pessoa encontrada com o nome '%s'.\n", nome);
    }
    else {
        printf("%d pessoa(s) encontrada(s).\n", encontrados);
    }
}

void busca_por_mes_de_aniversario_ex1(const Agenda_Ex1* agenda, int mes) {
    int encontrados = 0;
    printf("\n--- Busca por Mês de Aniversário: %02d ---\n", mes);
    for (int i = 0; i < agenda->total; i++) {
        if (agenda->pessoas[i].aniversario.mes == mes) {
            imprime_pessoa_ex1(&agenda->pessoas[i], 1);
            encontrados++;
        }
    }
    if (encontrados == 0) {
        printf("Nenhuma pessoa encontrada com aniversário no mês %02d.\n", mes);
    }
    else {
        printf("%d pessoa(s) encontrada(s).\n", encontrados);
    }
}

void busca_por_dia_e_mes_de_aniversario_ex1(const Agenda_Ex1* agenda, int dia, int mes) {
    int encontrados = 0;
    printf("\n--- Busca por Dia e Mês de Aniversário: %02d/%02d ---\n", dia, mes);
    for (int i = 0; i < agenda->total; i++) {
        if (agenda->pessoas[i].aniversario.dia == dia && agenda->pessoas[i].aniversario.mes == mes) {
            imprime_pessoa_ex1(&agenda->pessoas[i], 1);
            encontrados++;
        }
    }
    if (encontrados == 0) {
        printf("Nenhuma pessoa encontrada com aniversário em %02d/%02d.\n", dia, mes);
    }
    else {
        printf("%d pessoa(s) encontrada(s).\n", encontrados);
    }
}

Pessoa_Ex1 ler_nova_pessoa_ex1() {
    Pessoa_Ex1 p;
    printf("\n--- Cadastro de Nova Pessoa ---\n");

    printf("Nome: ");
    ler_string(p.nome, MAX_STRING);

    printf("E-mail: ");
    ler_string(p.email, MAX_STRING);

    printf("--- Endereço ---\n");
    printf("Rua: ");
    ler_string(p.endereco.rua, MAX_STRING);
    printf("Número: ");
    ler_string(p.endereco.numero, 10);
    printf("Complemento (opcional, enter para pular): ");
    ler_string(p.endereco.complemento, MAX_STRING);
    printf("Bairro: ");
    ler_string(p.endereco.bairro, MAX_STRING);
    printf("CEP: ");
    ler_string(p.endereco.cep, 10);
    printf("Cidade: ");
    ler_string(p.endereco.cidade, MAX_STRING);
    printf("Estado (sigla, ex: SP): ");
    ler_string(p.endereco.estado, 3);
    printf("País: ");
    ler_string(p.endereco.pais, MAX_STRING);

    printf("--- Telefone ---\n");
    printf("DDD: ");
    scanf("%d", &p.telefone.ddd);
    limpar_buffer_entrada();
    printf("Número: ");
    ler_string(p.telefone.numero, 10);

    printf("--- Data de Aniversário ---\n");
    printf("Dia: ");
    scanf("%d", &p.aniversario.dia);
    limpar_buffer_entrada();
    printf("Mês: ");
    scanf("%d", &p.aniversario.mes);
    limpar_buffer_entrada();
    printf("Ano: ");
    scanf("%d", &p.aniversario.ano);
    limpar_buffer_entrada();

    return p;
}

void menu_principal_ex1(Agenda_Ex1* agenda) {
    int opcao, mes, dia;
    char nome_busca[MAX_STRING];
    char nome_retira[MAX_STRING];
    Pessoa_Ex1 nova_pessoa;

    // Dados de teste para facilitar a demonstração
    Pessoa_Ex1 p1 = { "Alice Silva", "alice@email.com", {"Rua A", "100", "", "Centro", "12345-678", "Sao Paulo", "SP", "Brasil"}, {11, "987654321"}, {15, 5, 1990} };
    Pessoa_Ex1 p2 = { "Bruno Costa", "bruno@email.com", {"Av B", "20", "Apto 101", "Jardins", "87654-321", "Rio de Janeiro", "RJ", "Brasil"}, {21, "912345678"}, {15, 5, 1985} };
    Pessoa_Ex1 p3 = { "Carlos Santos", "carlos@email.com", {"Rua C", "300", "", "Vila Nova", "11111-111", "Curitiba", "PR", "Brasil"}, {41, "999998888"}, {10, 12, 2000} };
    Pessoa_Ex1 p4 = { "Daniela Lima", "daniela@email.com", {"Rua D", "40", "", "Centro", "22222-222", "Sao Paulo", "SP", "Brasil"}, {11, "977776666"}, {25, 8, 1995} };

    insere_pessoa_ex1(agenda, &p1);
    insere_pessoa_ex1(agenda, &p2);
    insere_pessoa_ex1(agenda, &p3);
    insere_pessoa_ex1(agenda, &p4);

    do {
        printf("\n================ EXERCÍCIO 1: AGENDA DE TELEFONES ================\n");
        printf("1. Inserir Pessoa (ordem alfabética)\n");
        printf("2. Retirar Pessoa\n");
        printf("3. Buscar por Nome\n");
        printf("4. Buscar por Mês de Aniversário\n");
        printf("5. Buscar por Dia e Mês de Aniversário\n");
        printf("6. Imprimir Agenda (Nome, Telefone, E-mail)\n");
        printf("7. Imprimir Agenda (Todos os Dados)\n");
        printf("0. Voltar ao Menu Principal\n");
        printf("Escolha uma opção: ");

        if (scanf("%d", &opcao) != 1) {
            limpar_buffer_entrada();
            opcao = -1;
            continue;
        }
        limpar_buffer_entrada();

        switch (opcao) {
        case 1:
            nova_pessoa = ler_nova_pessoa_ex1();
            insere_pessoa_ex1(agenda, &nova_pessoa);
            break;
        case 2:
            printf("Digite o nome da pessoa a ser removida: ");
            ler_string(nome_retira, MAX_STRING);
            retira_pessoa_ex1(agenda, nome_retira);
            break;
        case 3:
            printf("Digite o nome para busca: ");
            ler_string(nome_busca, MAX_STRING);
            busca_por_primeiro_nome_ex1(agenda, nome_busca);
            break;
        case 4:
            printf("Digite o mês de aniversário (1-12): ");
            if (scanf("%d", &mes) == 1) {
                limpar_buffer_entrada();
                if (mes >= 1 && mes <= 12) {
                    busca_por_mes_de_aniversario_ex1(agenda, mes);
                }
                else {
                    printf("Mês inválido.\n");
                }
            }
            else {
                limpar_buffer_entrada();
                printf("Entrada inválida.\n");
            }
            break;
        case 5:
            printf("Digite o dia de aniversário: ");
            if (scanf("%d", &dia) == 1) {
                limpar_buffer_entrada();
                printf("Digite o mês de aniversário: ");
                if (scanf("%d", &mes) == 1) {
                    limpar_buffer_entrada();
                    if (dia >= 1 && dia <= 31 && mes >= 1 && mes <= 12) {
                        busca_por_dia_e_mes_de_aniversario_ex1(agenda, dia, mes);
                    }
                    else {
                        printf("Data inválida.\n");
                    }
                }
                else {
                    limpar_buffer_entrada();
                    printf("Entrada inválida para o mês.\n");
                }
            }
            else {
                limpar_buffer_entrada();
                printf("Entrada inválida para o dia.\n");
            }
            break;
        case 6:
            imprime_agenda_ex1(agenda, 0);
            break;
        case 7:
            imprime_agenda_ex1(agenda, 1);
            break;
        case 0:
            printf("Voltando ao Menu Principal.\n");
            break;
        default:
            printf("Opção inválida. Tente novamente.\n");
        }
    } while (opcao != 0);
}

// EXERCÍCIO 2: AGENDA DE COMPROMISSOS

// b) Define o tamanho do vetor
#define TAMANHO_AGENDA_EX2 20
#define MAX_TEXTO_EX2 201

// a) Estrutura para Data
typedef struct {
    int dia;
    int mes;
    int ano;
} Data_Ex2;

// a) Estrutura para Horário
typedef struct {
    int hora;
    int minuto;
    int segundo;
} Horario_Ex2;

// a) Estrutura para Compromisso
typedef struct {
    char texto[MAX_TEXTO_EX2];
    Data_Ex2 data;
    Horario_Ex2 horario;
} Compromisso_Ex2;

// Protótipos das funções do Ex2
void inicializa_compromissos_ex2(Compromisso_Ex2 agenda[], int tamanho);
void imprime_compromissos_ex2(const Compromisso_Ex2 agenda[], int tamanho);
void executa_ex2();

// Implementações do Ex2
void inicializa_compromissos_ex2(Compromisso_Ex2 agenda[], int tamanho) {
    srand(time(NULL));
    for (int i = 0; i < tamanho; i++) {
        agenda[i].data.dia = rand_range(1, 20);
        agenda[i].data.mes = rand_range(1, 12);
        agenda[i].data.ano = rand_range(2016, 2024);
        agenda[i].horario.hora = rand_range(0, 23);
        agenda[i].horario.minuto = rand_range(0, 59);
        agenda[i].horario.segundo = rand_range(0, 59);
        strcpy(agenda[i].texto, "Compromisso de teste gerado aleatoriamente.");
    }
}

void imprime_compromissos_ex2(const Compromisso_Ex2 agenda[], int tamanho) {
    printf("\n======== EXERCÍCIO 2: Lista de Compromissos (%d total) ========\n", tamanho);
    for (int i = 0; i < tamanho; i++) {
        printf("Compromisso %d:\n", i + 1);
        printf("Data: %02d/%02d/%d\n",
            agenda[i].data.dia,
            agenda[i].data.mes,
            agenda[i].data.ano);
        printf("Horario: %02d:%02d:%02d\n",
            agenda[i].horario.hora,
            agenda[i].horario.minuto,
            agenda[i].horario.segundo);
        printf("Texto: %s\n", agenda[i].texto);
        if (i < tamanho - 1) {
            printf("-------------------------------------------------\n");
        }
    }
    printf("=================================================\n");
}

void executa_ex2() {
    Compromisso_Ex2 agenda[TAMANHO_AGENDA_EX2];
    inicializa_compromissos_ex2(agenda, TAMANHO_AGENDA_EX2);
    imprime_compromissos_ex2(agenda, TAMANHO_AGENDA_EX2);
}

// EXERCÍCIO 3

#define MAX_SOLDADOS 100
#define MAX_NOME 50

// Estrutura para a Lista Contígua de Soldados
typedef struct {
    char nomes[MAX_SOLDADOS][MAX_NOME];
    int total;
} ListaSoldados_Ex3;

// Protótipos das funções do Ex3
void inicializa_lista_ex3(ListaSoldados_Ex3* lista);
void adiciona_soldado_ex3(ListaSoldados_Ex3* lista, const char* nome);
void remove_soldado_ex3(ListaSoldados_Ex3* lista, int indice);
void problema_josephus_ex3(ListaSoldados_Ex3* lista);
void executa_ex3();

// Implementações do Ex3
void inicializa_lista_ex3(ListaSoldados_Ex3* lista) { lista->total = 0; }

void adiciona_soldado_ex3(ListaSoldados_Ex3* lista, const char* nome) {
    if (lista->total < MAX_SOLDADOS) {
        strcpy(lista->nomes[lista->total], nome);
        lista->total++;
    }
    else {
        printf("Erro: Lista de soldados cheia.\n");
    }
}

void remove_soldado_ex3(ListaSoldados_Ex3* lista, int indice) {
    if (indice >= 0 && indice < lista->total) {
        for (int i = indice; i < lista->total - 1; i++) {
            strcpy(lista->nomes[i], lista->nomes[i + 1]);
        }
        lista->total--;
    }
}

void problema_josephus_ex3(ListaSoldados_Ex3* lista) {
    if (lista->total == 0) {
        printf("A lista de soldados está vazia.\n");
        return;
    }

    int opcao_inicio;
    int indice_inicio = 0;
    char nome_inicio[MAX_NOME];

    printf("\n--- Opção de Início de Contagem ---\n");
    printf("a) Iniciar contagem a partir do primeiro soldado da lista (1)\n");
    printf("b) Iniciar contagem a partir de um soldado sorteado aleatoriamente (2)\n");
    printf("c) Informar o nome do soldado para iniciar a contagem (3)\n");
    printf("Escolha a opção (1, 2 ou 3): ");
    scanf("%d", &opcao_inicio);
    limpar_buffer_entrada();

    switch (opcao_inicio) {
    case 1:
        indice_inicio = 0;
        break;
    case 2: {
        srand(time(NULL));
        indice_inicio = rand() % lista->total;
        printf("\nSaída:\n");
        printf("Soldado sorteado para iniciar: %s\n", lista->nomes[indice_inicio]);
        break;
    }
    case 3: {
        printf("Digite o nome do soldado para iniciar a contagem: ");
        ler_string(nome_inicio, MAX_NOME);
        int encontrado = 0;
        for (int i = 0; i < lista->total; i++) {
            if (strcmp(lista->nomes[i], nome_inicio) == 0) {
                indice_inicio = i;
                encontrado = 1;
                break;
            }
        }
        if (!encontrado) {
            printf("Soldado '%s' não encontrado. Iniciando a partir do primeiro.\n", nome_inicio);
            indice_inicio = 0;
        }
        break;
    }
    default:
        printf("Opção inválida. Iniciando a partir do primeiro soldado.\n");
        indice_inicio = 0;
        break;
    }

    srand(time(NULL) + 1);
    int passo = rand_range(2, 10);
    printf("Número sorteado (passo de eliminação): %d\n", passo);

    int atual = indice_inicio;
    int eliminados_count = 0;

    printf("\nSoldados eliminados (na ordem de eliminação):\n");

    while (lista->total > 1) {
        int indice_eliminado = (atual + passo - 1) % lista->total;

        printf("%d. %s\n", eliminados_count + 1, lista->nomes[indice_eliminado]);
        eliminados_count++;

        remove_soldado_ex3(lista, indice_eliminado);

        if (lista->total > 0) {
            atual = indice_eliminado % lista->total;
        }
    }

    if (lista->total == 1) {
        printf("\n================================================\n");
        printf("SOLDADO SOBREVIVENTE: %s\n", lista->nomes[0]);
        printf("================================================\n");
    }
    else {
        printf("\nErro: Nenhum sobrevivente encontrado (lista vazia).\n");
    }
}

void executa_ex3() {
    ListaSoldados_Ex3 lista;
    inicializa_lista_ex3(&lista);

    adiciona_soldado_ex3(&lista, "Soldado Alfa");
    adiciona_soldado_ex3(&lista, "Soldado Bravo");
    adiciona_soldado_ex3(&lista, "Soldado Charlie");
    adiciona_soldado_ex3(&lista, "Soldado Delta");
    adiciona_soldado_ex3(&lista, "Soldado Echo");
    adiciona_soldado_ex3(&lista, "Soldado Foxtrot");
    adiciona_soldado_ex3(&lista, "Soldado Golf");

    printf("\n======== EXERCÍCIO 3: PROBLEMA DE JOSEPHUS ========\n");
    printf("Lista inicial de soldados (%d total):\n", lista.total);
    for (int i = 0; i < lista.total; i++) {
        printf("- %s\n", lista.nomes[i]);
    }

    problema_josephus_ex3(&lista);
}

int main() {
    int opcao;
    Agenda_Ex1 minha_agenda_ex1;
    inicializa_agenda_ex1(&minha_agenda_ex1);

    do {
        printf("\n================ MENU PRINCIPAL DE EXERCÍCIOS ================\n");
        printf("Selecione o exercício que deseja executar:\n");
        printf("1. Exercício 1: Agenda de Telefones\n");
        printf("2. Exercício 2: Agenda de Compromissos\n");
        printf("3. Exercício 3: Problema de Josephus\n");
        printf("0. Sair do Programa\n");
        printf("Escolha uma opção: ");

        if (scanf("%d", &opcao) != 1) {
            limpar_buffer_entrada();
            opcao = -1;
            continue;
        }
        limpar_buffer_entrada();

        switch (opcao) {
        case 1:
            menu_principal_ex1(&minha_agenda_ex1);
            break;
        case 2:
            executa_ex2();
            break;
        case 3:
            executa_ex3();
            break;
        case 0:
            printf("Encerrando o programa.\n");
            break;
        default:
            printf("Opção inválida. Tente novamente.\n");
        }
    } while (opcao != 0);

    return 0;
}