#include <stdio.h>
#include <stdlib.h>
#include "Projeto.h"
#include <locale.h>
#include <time.h>

int menu;
DADO infoAlunos;
PILHA pilha;
int c;
LISTA lista;
int matricula;

int main(void) {
      setlocale(LC_ALL, "Portuguese_Brazil.1252");
    printf("           *************************************************\n");
    printf("           *                                               *\n");
    printf("           *                 BEM-VINDOS                    *\n");
    printf("           *                                               *\n");
    printf("           *              CRECHE DA AMIZADE                *\n");
    printf("           *                                               *\n");
    printf("           *                  WELCOME                      *\n");
    printf("           *                                               *\n");
    printf("           *************************************************\n");
    getchar();
    system("cls");
    LerDadosAlunos(&lista);

    do {
        printf("\nINSIRA UMA DAS OP«’ES ABAIXO\n");
        printf("1 - Nova MatrÌcula\n");
        printf("2 - Mostrar Todos Alunos\n");
        printf("3 - Pesquisa Por MatrÌcula\n");
        printf("4 - Excluir Aluno\n");
        printf("5 - Quantidade de Alunos\n");
        printf("6 - Restaurar aluno\n");
        printf("7 - Sair\n");
        printf("OpÁ„o desejada:");
        scanf("%d", &menu);

        switch (menu) {
            case 1:
                printf("Insira o nome do aluno:");
                scanf(" %s", infoAlunos.nome);
                do {
                    srand(time(NULL));
                    infoAlunos.matricula = (rand() % 60)
                    ;
                    printf("MatrÌcula sorteada: %d\n", infoAlunos.matricula);
                } while (infoAlunos.matricula < 1 || infoAlunos.matricula > 60);

                do {
                    printf("Insira o dia de nascimento:");
                    scanf("%d", &infoAlunos.dia);
                } while (infoAlunos.dia < 1 || infoAlunos.dia > 31);
                do {
                    printf("Insira o mes de nascimento:");
                    scanf("%d", &infoAlunos.mes);
                } while (infoAlunos.mes < 1 || infoAlunos.mes > 12);

                do {
                    printf("Insira o ano de nascimento:");
                    scanf("%d", &infoAlunos.ano);
                } while (infoAlunos.ano < 0);

                printf("Nome da turma:");
                scanf("%s", infoAlunos.turma);

                if (NovaMatricula(&lista, infoAlunos) == SUCESSO) {
                    printf("\nMatrÌcula inserida com sucesso\n");
                    printf("nome do Aluno: %s\nMatrÌcula do Aluno: %d\nDataNascimento: %d/%d/%d\nTurma: %s\n",
                           infoAlunos.nome, infoAlunos.matricula,
                           infoAlunos.dia, infoAlunos.mes,
                           infoAlunos.ano, infoAlunos.turma);
                    gravarDados(lista);
                }
                break;

            case 2:
                VerTodosAlunos(&lista);
                break;

            case 3:
                printf("Digite a matrÌcula do aluno procurado:");
                scanf("%d", &matricula);

                if (ConsultarAluno(&lista, matricula, &infoAlunos) == SUCESSO) {
                    printf("\nNome do Aluno: %s\nMatrÌcula do Aluno: %d\nDataNascimento: %d/%d/%d\nTurma: %s\n",
                           infoAlunos.nome, infoAlunos.matricula,
                           infoAlunos.dia, infoAlunos.mes,
                           infoAlunos.ano, infoAlunos.turma);
                } else {
                    printf("\nCÛdigo inexistente\n");
                }
                break;

            case 4:
                printf("Digite a matrÌcula do aluno que ser· excluÌda:");
                scanf("%d", &matricula);

                if (ExcluirMatricula(&lista, matricula, &infoAlunos, &pilha) == SUCESSO) {
                    printf("\nDados excluÌdos com sucesso");
                    printf("\nNome do Aluno: %s\nMatrÌcula do Aluno: %d\nDataNascimento: %d/%d/%d\nTurma: %s\n",
                           infoAlunos.nome, infoAlunos.matricula,
                           infoAlunos.dia, infoAlunos.mes,
                           infoAlunos.ano, infoAlunos.turma);
                    gravarDados(lista);
                } else {
                    printf("\nN„o h· matrÌculas no sistema ou cÛdigo inv·lido\n");
                }
                break;

            case 5:
                if (quantidadeDeAlunos(lista) >= 0) {
                    printf("\nQuantidade de alunos = %d\n", quantidadeDeAlunos(lista));
                }
                break;

            case 6:
                if (RestaurarAluno(&lista, &pilha) == PILHA_VAZIA) {
                    printf("\nN√O H¡Å NADA NA PILHA\n");
                } else {
                    printf("\nMatrÌcula restaurada com sucesso \n");
                    printf("\nAlunos apÛs restauraÁ„o:\n");
                    VerTodosAlunos(&lista);
                    gravarDados(lista);
                }
        }
    } while (menu != 7);
}
