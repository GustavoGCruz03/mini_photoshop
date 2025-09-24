#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIST_SIZE 100

// STRUCT PARA A IMAGEM

typedef struct {
    int h,w; 
    int cinza;
    int *pixel;
} imgb;

// STRUCTS PARA A LISTA DE STRINGS COM OS NOMES DAS IMAGENS

struct Item
{
    char* str; // string armazenada
    struct Item* next; // ponteiro para objeto do mesmo tipo
    struct Item* prev; //             |  |
};

// Vamos novamente trabalhar só com ponteiros
typedef struct Item* item;

typedef struct
{
    item first; // primeiro elemento da lista
    int last;
} dList;

typedef dList* dlist;

//-----------------------------------------------------------------------------------//

//Lista e suas operações
dlist new_list();//Feito
void del_lista(dlist L);//Feito
void print_list(dlist L);//Feito
void bubbleSort(char **array, int size);//Feito
bool insertAt(dlist L, char *str, int pos);//Feito
bool remove_nome(dlist L, const char *str);//Feito
bool to_file(char *str, dlist L);//Feito
bool from_file(char *str, dlist L);//Feito

//Imagens e suas operações
bool carrega_imagem(char* str, imgb* I); //Feito
bool salva_imagem(char* nome_arquivo, imgb* imagem); //Feito
void libera_imagem(imgb* imagem);//Feito
bool limiar_lista(dlist L, int lim); //Feito
void limiarizar_imagem(imgb* I, int limiar); //Feito
bool inverte_cor_lista(dlist L);//Feito
void inverte_cor(imgb *imagem);//Feito
bool espH_lista(dlist L);//Feito
void espelhar_horizontalmente(imgb *imagem);//Feito
bool espV_lista(dlist L);//Feito
void espelhar_verticalmente(imgb *imagem);//Feito
