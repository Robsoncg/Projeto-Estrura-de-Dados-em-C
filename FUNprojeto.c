#include <stdio.h>
#include <stdlib.h>
#include "Projeto.h"

void criaPilha(PILHA *pi) {
   pi->topo = NULL;
}

void criaLista(LISTA *li) {
   li->inicio = NULL;
}

int NovaMatricula(LISTA *li, DADO dado) {
   Nodo *pnovo = (Nodo *) malloc(sizeof(Nodo));
   if (pnovo == NULL) {
      return FALTOU_MEMORIA;
   }
   pnovo->infor = dado;  
   pnovo->prox = li->inicio; 
   li->inicio = pnovo; 
   return SUCESSO;
}

void VerTodosAlunos(LISTA *li) {
   Nodo *aux = li->inicio;
   while (aux != NULL) {
      printf("\nNome do Aluno: %s\nMatrícula do Aluno: %d\nDataNascimento: %d/%d/%d\nTurma: %s\n",
             aux->infor.nome, aux->infor.matricula,
             aux->infor.dia, aux->infor.mes,
             aux->infor.ano, aux->infor.turma);
      aux = aux->prox;
   }
}

int ConsultarAluno(LISTA *li, int matricula, DADO *dado) {
   Nodo *aux = li->inicio;
   for (li->inicio; aux != NULL; aux = aux->prox) {
      if (aux->infor.matricula == matricula) {
         *dado = aux->infor;
         return SUCESSO;
      }
   }
   return CODIGO_INEXISTENTE;
}

int ExcluirMatricula(LISTA *li, int matricula, DADO *dado, PILHA *pi) {
   if (li->inicio == NULL) {
      return LISTA_VAZIA;
   }
   Nodo *ant = NULL;
   Nodo *atual = li->inicio;

   while (atual != NULL) {
      if (atual->infor.matricula == matricula) {
         *dado = atual->infor;
         backup(pi, *dado);
         if (ant == NULL) {
            li->inicio = atual->prox;
         } else {
            ant->prox = atual->prox;
         }
         free(atual);
         return SUCESSO;
      }
      ant = atual;
      atual = atual->prox;
   }
   return CODIGO_INEXISTENTE;
}

int quantidadeDeAlunos(LISTA li) {
   int c = 0;
   Nodo *aux;
   for (aux = li.inicio; aux != NULL; aux = aux->prox) {
      c++;
   }
   return c;
}

void backup(PILHA *pi, DADO dado) {
   Nodo *novo = (Nodo *) malloc(sizeof(Nodo));
   if (novo != NULL) {
      novo->infor = dado;
      novo->prox = pi->topo;
      pi->topo = novo;
   }
}

int desempilhar(PILHA *pi, DADO *dado) {
   if (pi->topo == NULL) {
      return PILHA_VAZIA;
   }
   Nodo *aux = pi->topo;
   *dado = aux->infor;
   pi->topo = aux->prox;
   free(aux);
   return SUCESSO;
}

int RestaurarAluno(LISTA *li, PILHA *pi) {
   DADO dado;
   if (desempilhar(pi, &dado) == PILHA_VAZIA) {
      return PILHA_VAZIA;
   }
   return NovaMatricula(li, dado);
}

int gravarDados(LISTA li) {
   FILE *arq;
   Nodo *pAux = li.inicio;
   arq = fopen("BancodeDadosALUNOS.txt", "w");
   while (pAux != NULL) {
      fprintf(arq, "\nNome do Aluno: %s\nMatricula do Aluno: %d\nDataNascimento: %d/%d/%d\nTurma: %s\n",
              pAux->infor.nome, pAux->infor.matricula,
              pAux->infor.dia, pAux->infor.mes,
              pAux->infor.ano, pAux->infor.turma);
      pAux = pAux->prox;
   }
   fclose(arq);
   return SUCESSO;
}

void LerDadosAlunos(LISTA *li) {
   FILE *arq = fopen("BancodeDadosALUNOS.txt", "r");
   char dadosLista[2000];
   DADO dado;

   if (arq == NULL) {
      printf("Erro ao abrir o arquivo.\n");
      return;
   }

   while (fgets(dadosLista, sizeof(dadosLista), arq)) {
      if (sscanf(dadosLista, "Nome do Aluno: %s", dado.nome) == 1) {
         if (fgets(dadosLista, sizeof(dadosLista), arq) && sscanf(dadosLista, "Matricula do Aluno: %d", &dado.matricula)
             == 1) {
            if (fgets(dadosLista, sizeof(dadosLista), arq) && sscanf(dadosLista, "DataNascimento: %d/%d/%d", &dado.dia,
                                                                     &dado.mes, &dado.ano) == 3) {
               if (fgets(dadosLista, sizeof(dadosLista), arq) && sscanf(dadosLista, "Turma: %s", dado.turma) == 1) {
                  NovaMatricula(li, dado);
               }
            }
         }
      }
   }
   fclose(arq);
}
