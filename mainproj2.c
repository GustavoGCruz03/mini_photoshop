#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include "proj2.h"

/*

Projeto para matéria Algoritmos e Técnicas de Programação II da faculdade. Feito em 2023.
Project for the Algorithms and Programming Techniques II course at university. Made in 2023.
Gustavo Gomes da Cruz

*/


// gcc mainproj2.c proj2.c -o main

void helper()
{
    printf("GERENCIADOR DA LISTA DE NOMES\n");
    printf("Funções que gerenciam a lista com os nomes das imagens.\n");
    printf(" ./main nome.bin cria v /=> Cria arquivo com uma lista e inicializa o primeiro item (string v).\n"); // create list with first item
    printf(" ./main nome.bin insere /=> Insere string na lista já criada. \n"); // insert item in list
    printf(" ./main nome.bin remove string /=> Remove da lista a string fornecida. \n"); // remove item from list
    printf(" ./main nome.bin print /=> Imprime elementos da lista na tela (ordenados). \n\n");// print list
    printf("MANIPULADOR DE IMAGENS\n");
    printf("As operações serão realizadas em todas as imagens que tem seu nome na lista.\n");
    printf(" ./main nome.bin limiar q /=> Faz o limiar com parâmetro 'q' nas imagens.\n"); // threshold
    printf(" ./main nome.bin inverte /=> Inverte as cores nas imagens.\n"); // reverse colors
    printf(" ./main nome.bin horizontal /=> Faz espelhamento HORIZONTAL nas imagens.\n"); // horizontal mirror
    printf(" ./main nome.bin vertical /=> Faz espelhamento VERTICAL nas imagens.\n"); // vertical mirror
}

void finish(bool check, char* filename, dlist L)
{
    if (check)
    {
        bool aux = to_file(filename,L);
        if (aux)
        {
            printf("\n Operação realizada com sucesso. \n");
        }
        else
        {
            printf("\n Falha ao salvar arquivo. \n");
        }
        return;
    }
}

void cmd_invalido()
{
    printf("\n Comando inválido. Digite help para ajuda. \n");
}

int main(int argc, char *argv[])
{
    if (argc==2)
    {
        if (strcmp(argv[1],"help")==0)
        {
            helper(); return 0;
        }
        cmd_invalido(); return 0;
    }

    if (argc>2 && argc<6)
    {
        dlist L =new_list();
        bool check;

        //Função de criação de lista
        if (strcmp(argv[2],"cria")==0 && argc==4)
        {
            char *v;
            v = (char *)malloc(strlen(argv[3]) + 1);  // +1 para o caractere nulo
            if (v == NULL) {
                printf("Erro de alocação de memória\n");
                return 1;
            }
            strcpy(v, argv[3]);
            sscanf(argv[3]," %s",v);
            // Verifica se os últimos quatro caracteres são ".pgm" para ter certeza que o formato está correeto
            if (strlen(v) >= 4 && strcmp(v + strlen(v) - 4, ".pgm") == 0) {
                check = insertAt(L, v, 0);
            } else {
                printf("O arquivo não eh '.pgm'\n");
            }
            //check = insertAt(L,v,0);
            finish(check,argv[1],L);
            del_lista(L);
            free(v);
            return 0;
        }

        //Funções de manipulação, tanto de listas quanto de imagens.
        check = from_file(argv[1],L);
        if (check)
        {
            check = false; //reinicia variável de checagem
            if (strcmp(argv[2],"insere")==0 && argc==4)
            {
                char v[MAX_LIST_SIZE];
                sscanf(argv[3]," %s",v);
                // Verifica se os últimos quatro caracteres são ".pgm" para ter certeza que o formato está correeto
                if (strlen(v) >= 4 && strcmp(v + strlen(v) - 4, ".pgm") == 0) {
                    check = insertAt(L, v, 1); // colocando sempree na posição 1, a lista será ordenada na hora de printar
                } else {
                    printf("O arquivo não eh '.pgm'\n");
                }
            } 
            if (strcmp(argv[2], "remove") == 0 && argc == 4) {
                if (remove_nome(L, argv[3])) {
                    printf("\nArquivo removido com sucesso da lista.\n");
                    to_file(argv[1], L);
                } else {
                    printf("\nArquivo não encontrado na lista.\n");
                }
            }
            if (strcmp(argv[2],"print")==0 && argc==3)
            {
                printf("Imagens na lista (em ordem alfabética): \n\n");
                print_list(L);
            }
            if (strcmp(argv[2], "limiar") == 0 && argc == 4) {
                int lim;
                sscanf(argv[3],"%d",&lim);
                limiar_lista(L,lim);
            }
            if (strcmp(argv[2], "inverte") == 0 && argc == 3) {
                inverte_cor_lista(L);
            }
            if (strcmp(argv[2], "horizontal") == 0 && argc == 3) {
                espH_lista(L);
            }
            if (strcmp(argv[2], "vertical") == 0 && argc == 3) {
                espV_lista(L);
            }
        }
        finish(check,argv[1],L);
        del_lista(L);
        return 0;
    }
    cmd_invalido();
    return 0;
}