#ifndef PROJETO_H
#define PROJETO_H
#define SUCESSO 0
#define LISTA_VAZIA 1
#define FALTOU_MEMORIA 2
#define CODIGO_INEXISTENTE 3
#define PILHA_VAZIA 4
#define ERRO_LEITURA_DADOS 5

typedef struct {
    int matricula;
    int dia, mes, ano;
    char nome[100];
    char turma[100];
} DADO;

typedef struct nodo Nodo;

struct nodo {
    DADO infor;
    Nodo *ant;
    Nodo *prox;
};

typedef struct {
    Nodo *inicio;
    Nodo *fim;
    int n;
} LISTA;

typedef struct {
    Nodo *topo;
} PILHA;

void criarLista(LISTA *li);

void criaPilha(PILHA *pi);

int NovaMatricula(LISTA *li, DADO dado);

void VerTodosAlunos(LISTA *li);

int ConsultarAluno(LISTA *li, int matricula, DADO *dado);

int ExcluirMatricula(LISTA *li, int matricula, DADO *dado, PILHA *pi);

int quantidadeDeAlunos(LISTA li);

int gravarDados(LISTA li);

void LerDadosAlunos(LISTA *li);

void backup(PILHA *pi, DADO dado);

int desempilhar(PILHA *pi, DADO *dado);

int RestaurarAluno(LISTA *li, PILHA *pi);

#endif
