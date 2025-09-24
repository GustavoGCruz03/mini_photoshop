#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "proj2.h"

#define MAX_LIST_SIZE 100

/*

    LISTAS

*/


dlist new_list() {
    dlist newList = (dlist)malloc(sizeof(dList));
    if (newList == NULL) {
        printf("Erro na alocação.\n");
    }
    newList->first = NULL;
    newList->last = 0;
    return newList;
}

void del_lista(dlist L) {
    item current = L->first;
    while (current != NULL) {
        item next = current->next;
        free(current->str); // liberar a memória da string
        free(current);
        current = next;
    }
    free(L);
}

void bubbleSort(char **str, int tam) { // Bubble sort de strings
    for (int i = 0; i < tam - 1; i++) {
        for (int j = 0; j < tam - i - 1; j++) {
            if (strcmp(str[j], str[j + 1]) > 0) {
                /* Aqui usei 'strcmp' para comparar letra 
                por letra das strings str[j] e str[j+1] 
                em um laço duplo, para todas as strings
                serem comparadas entre si. Conforme o laço
                acha letras "maiores" em uma string comparada
                a outra ele vai jogando a string para o final
                do array */
                char *aux = str[j]; // Usando auxiliar para efetuar a trocas
                str[j] = str[j + 1];
                str[j + 1] = aux;
            }
        }
    }
}


// Função para imprimir a lista de strings em ordem alfabética
void print_list(dlist L) {
    // Criando um array de strings para armazenar os elementos da lista
    char **stringArray = (char **)malloc(L->last * sizeof(char *));
    if (stringArray == NULL) {
        printf("Erro ao alocar memória");
        exit(EXIT_FAILURE);
    }

    // Preenchendo o array com as strings da lista
    item current = L->first;
    int i = 0;
    while (current != NULL) {
        stringArray[i] = current->str;
        current = current->next;
        i++;
    }

    // Usando o bubble sort para ordenar
    bubbleSort(stringArray, L->last);

    // Imprimindo as strings ordenadas
    for (int j = 0; j < L->last; j++) {
        printf("%s\n", stringArray[j]);
    }
    free(stringArray);
}


// Função para inserir uma string na lista em uma posição específica

bool insertAt(dlist L, char* str, int pos) {
    item novo_item = (item)malloc(sizeof(struct Item)); // Alocando memória para o novo item
    novo_item->str = (char *)malloc(strlen(str) + 1);
    if (novo_item->str != NULL) {
        strcpy(novo_item->str, str);
    } else {
        printf("Erro\n");
    }
    novo_item->next = NULL;

    if (L->first == NULL) {
        // Lista vazia, insira no início
        L->first = novo_item;
    } else {
        // Encontre o último item
        item last_item = L->first;
        while (last_item->next != NULL) {
            last_item = last_item->next;
        }

        item current = L->first;
        while (current != NULL) { // La~ço para verificar se o nome ja existe na lista
            if (strcmp(current->str, str) == 0) {
                printf("O nome já existe na lista.\n");
                free(novo_item->str);
                free(novo_item);
                return false;
            }
        current = current->next;
    }
        // Insira o novo item no final
        last_item->next = novo_item;
    }

    L->last++;
    return true;
}

// Remove da lista o elemento com o nome especificado
bool remove_nome(dlist lista, const char *str) {
    if (lista == NULL || str == NULL) {  // Erro caso o argumento não seja colocado
        printf("Parâmetros inválidos.\n");
        return false;
    }

    item atual = lista->first;
    item prev = NULL;

    while (atual != NULL) {
        if (atual->str == NULL) {
            printf("Erro: String na lista é nula.\n");
            return false;
        }

        //printf("Comparando: %s com %s\n", atual->str, str);  Linhaa de testes para ver se estava comparando certo

        if (strcmp(atual->str, str) == 0) {
            if (prev == NULL) {
                lista->first = atual->next;
            } else {
                prev->next = atual->next;
            }

            printf("Removendo: %s\n", atual->str);

            free(atual->str);
            free(atual);

            //printf("Remoção bem-sucedida.\n"); linha de testes também

            lista->last--;  // Atualizar a contagem de elementos

            return true;  // Remoção bem-sucedida
        }

        prev = atual;
        atual = atual->next;
    }

    printf("String não encontrada na lista: %s\n", str);
    return false;  // String não encontrada na lista
}

// Salva a lista em um arquivo
bool to_file(char *str, dlist L) {
    FILE* file = fopen(str, "w");
    if (file == NULL) {
        perror("Erro ao abrir o arquivo para escrita\n");
        return false;
    }

    item current = L->first;
    while (current != NULL) {
        fprintf(file, "%s\n", current->str);
        current = current->next;
    }

    fclose(file);
    return true;
}

// Carrega a lista de um arquivo
bool from_file(char *str, dlist L) {
    FILE* file = fopen(str, "r");
    if (file == NULL) {
        printf("Erro: esse arquivo de lista não existe.\n");
        return false;
    }

    char buffer[100];

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        // Teste para resolver alguns erros
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }

        // Adicionar o elemento à lista
        insertAt(L, buffer, L->last);
    }

    fclose(file);
    return true;
}


/*

    IMAGENS

*/


bool carrega_imagem(char *str, imgb *imagem) {
    FILE *arquivo = fopen(str, "r");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo para leitura: não existe ou NULL\n");
        return false;
    }

    // COMENTÁRIO IMPORTANTE
    /* Houveram alguns problemas testando com as imagens do banco de imagens
    https://people.sc.fsu.edu/~jburkardt/data/pgma/pgma.html postado 
    no classroom (como o professor mesmo avisou), nem mesmo a 'baboon' funcionou 
    no meu caso, então foquei os testes apenas na 'barbara.pgm', 'exemplo.pgm' 
    (tiradas do código resposta da atividade 4 e que estão no vídeo do professor 
    demonstrando o funcionamento esperado do projeto) e também um desenho pixelado 
    que eu fiz 'artmario.pgm' no GIMP pra ter um teste diferente a mais. (Essa 
    do Mario usa poucos tons de cinza então no limiar na maior parte dos casos 
    fica só uma silhueta branca ou preta, a manipulação dessa é mais perceptível
    nos espelhamentos e na inversão de cores). Todos os testes com essas 3
    imagens funcionaram como o esperado.  
    */
    char ver[3];
    if(fscanf(arquivo, " %2s", ver)!=1 || strcmp(ver,"P2")!=0){ 
        //Verificação se a primeira linha é "P2"
        printf("Erro de formato.\n");
    } else {
        // Depois passamos para a atribuição das dimensões e da quantidade
        // de tons que ficam abaixo da linha onde P2 está escrita
        fscanf(arquivo, "\n\n%d %d", &imagem->w, &imagem->h);
        fscanf(arquivo, "%d", &imagem->cinza);
    }

    // Alocar memória para os pixels
    imagem->pixel = (int *)malloc(sizeof(int) * imagem->w * imagem->h);
    if (imagem->pixel == NULL) {
        printf("Erro de alocação de memória");
        fclose(arquivo);
        return false;
    }

    // Leitura dos pixels
    for (int i = 0; i < imagem->w * imagem->h; ++i) {
        fscanf(arquivo, "%d", &imagem->pixel[i]);
    }

    //Essa linha era apenas para testar se as dimensões estavam sendo lidas corretamente
    //printf("largura: %d, altura: %d\n", imagem->w, imagem->h);

    fclose(arquivo);
    return true;
}

bool salva_imagem(char *nome_arquivo, imgb *imagem) {
    // Salvar a imagem no arquivo
    FILE *arquivo = fopen(nome_arquivo, "wb");
    if (arquivo == NULL) {
        perror("Erro ao abrir o arquivo para escrita");
        return false;
    }

    // Código P2, dimensões e tons de cinza
    fprintf(arquivo, "P2\n");
    fprintf(arquivo, "%d %d\n", imagem->w, imagem->h);
    fprintf(arquivo, "%d\n", imagem->cinza);

    // Pixels
    for (int i = 0; i < imagem->w * imagem->h; ++i) {
        fprintf(arquivo, "%d ", imagem->pixel[i]);
        if ((i + 1) % imagem->w == 0) {
            fprintf(arquivo, "\n");
        }
    }

    fclose(arquivo);
    return true;
}

void libera_imagem(imgb *imagem) {
    //libera a memoria alocada para os pixels da imagem
    free(imagem->pixel);
    imagem->pixel = NULL;
}

bool limiar_lista(dlist L, int limiar) {
    dlist novaLista = new_list();  // Criando uma nova lista para armazenar os nomes modificados
    item current = L->first;

    while (current != NULL) {
        if (strlen(current->str) >= 4 && strcmp(current->str + strlen(current->str) - 4, ".pgm") == 0) {
            // Verifica se o arquivo possui a extensão .pgm e carrega a imagem
            imgb imagem;
            if (carrega_imagem(current->str, &imagem)) {
                // Limiariza a imagem
                limiarizar_imagem(&imagem, limiar);

                // Gera o nome do arquivo da imagem limiarizada
                char nome_limiarizado[MAX_LIST_SIZE];
                sprintf(nome_limiarizado, "limiar_%d_%s", limiar, current->str);

                // Adiciona o nome modificado à nova lista
                insertAt(novaLista, nome_limiarizado, novaLista->last);

                // Salva a imagem limiarizada no arquivo
                salva_imagem(nome_limiarizado, &imagem);

                // Libera a memória da imagem
                libera_imagem(&imagem);

                printf("Imagem limiarizada e salva como %s\n", nome_limiarizado);
            } else {
                fprintf(stderr, "Erro ao carregar imagem %s\n", current->str);
            }
        } else {
            fprintf(stderr, "O arquivo %s não possui extensão .pgm\n", current->str);
        }

        current = current->next;
    }

    // Libera a memória da nova lista
    del_lista(novaLista);

    return true;
}


void limiarizar_imagem(imgb *imagem, int limiar) {
    for (int i = 0; i < imagem->w * imagem->h; i++) { // Dimensões multiplicadas para poder
        if (imagem->pixel[i] > limiar) {              // fazer o limiar em um único laço
            imagem->pixel[i] = imagem->cinza;
        } else {
            imagem->pixel[i] = 0;
        }
    }
}

bool inverte_cor_lista(dlist L) {
    dlist novaLista = new_list();  // Cria uma nova lista para armazenar os nomes modificados
    item current = L->first;
    while (current != NULL) {
        if (strlen(current->str) >= 4 && strcmp(current->str + strlen(current->str) - 4, ".pgm") == 0) {
            // Carrega a imagem do arquivo .pgm verificando novamente se o arquivo é realmente .pgm
            // Se aplicará nas outras operações de imagens também.
            imgb imagem;
            if (carrega_imagem(current->str, &imagem)) {
                // Inverte as cores da imagem
                inverte_cor(&imagem);

                // Gera o nome do arquivo da imagem com as cores invertidas
                char nome_invertida[MAX_LIST_SIZE];
                sprintf(nome_invertida, "invertida_%s", current->str);
                // Adiciona o nome modificado à nova lista
                insertAt(novaLista, nome_invertida, novaLista->last);

                // Salva a imagem limiarizada no arquivo
                salva_imagem(nome_invertida, &imagem);

                // Libera a memória da imagem
                libera_imagem(&imagem);

                printf("Imagem com cores invertidas e salva em %s\n", nome_invertida);
            } else {
                fprintf(stderr, "Erro ao carregar imagem %s\n", current->str);
            }
        } else {
            fprintf(stderr, "O arquivo %s não possui extensão .pgm\n", current->str);
        }
        // avança o contador.
        current = current->next;
    }

    // Libera a memória da nova lista
    del_lista(novaLista);
}

void inverte_cor(imgb *imagem){
    int tamanho = imagem->h * imagem->w;
    for (int i = 0; i < tamanho; i++) {
        imagem->pixel[i] = imagem->cinza - imagem->pixel[i];
    }
}

void espelhar_horizontalmente(imgb *imagem) {
    if (imagem == NULL || imagem->pixel == NULL) {
        printf("Erro.\n");
    }

    int meio = imagem->w / 2;  // Dividir horizontalmente a img
    int linha, coluna;

    for (linha = 0; linha < imagem->h; linha++) {
        for (coluna = 0; coluna < meio; coluna++) {
            int i_original = linha * imagem->w + coluna;
            int i_espelhado = linha * imagem->w + (imagem->w - 1 - coluna);
            /* Cada pixel de uma metade da imagem estará sendo trocado pelo pixel
            correspondente na outra metade, a mesma lógica se aplicará para 
            o espelhamento vertical */

            // Trocar os valores dos pixels para espelhar horizontalmente
            int aux = imagem->pixel[i_original]; // Usando auxiliar para realizar a troca
            imagem->pixel[i_original] = imagem->pixel[i_espelhado];
            imagem->pixel[i_espelhado] = aux;
        }
    }
}

bool espH_lista(dlist L) {
    dlist novaLista = new_list();  // Cria uma nova lista para armazenar os nomes modificados
    item current = L->first;
    while (current != NULL) {
        if (strlen(current->str) >= 4 && strcmp(current->str + strlen(current->str) - 4, ".pgm") == 0) {
            // Carrega a imagem do arquivo .pgm
            imgb imagem;
            if (carrega_imagem(current->str, &imagem)) {
                // Espelha horizontalmente a imagem
                espelhar_horizontalmente(&imagem);

                // Gera o nome do arquio
                char nome_espH[MAX_LIST_SIZE];
                sprintf(nome_espH, "espH_%s", current->str);
                // Adiciona o nome modificado à nova lista
                insertAt(novaLista, nome_espH, novaLista->last);

                // Salva a imagem no arquivo
                salva_imagem(nome_espH, &imagem);

                // Libera a memória da imagem
                libera_imagem(&imagem);

                printf("Imagem espelhada horizontalmente e salva em %s\n", nome_espH);
            } else {
                fprintf(stderr, "Erro ao carregar imagem %s\n", current->str);
            }
        } else {
            fprintf(stderr, "O arquivo %s não possui extensão .pgm\n", current->str);
        }
        //avança o "contador"
        current = current->next;
    }

    // Libera a memória da nova lista
    del_lista(novaLista);
}


void espelhar_verticalmente(imgb *imagem) {
    if (imagem == NULL || imagem->pixel == NULL) {
        printf("Erro.\n");
    }

    int meio = imagem->h / 2;
    int linha, coluna;

    for (linha = 0; linha < meio; linha++) {
        for (coluna = 0; coluna < imagem->w; coluna++) {
            int i_original = linha * imagem->w + coluna;
            int i_espelhado = (imagem->h - 1 - linha) * imagem->w + coluna;

            // Trocar os valores dos pixels para espelhar verticalmente usando a
            // mesma lógica de dividir a imagem usada no espelhamento horizontal
            int aux = imagem->pixel[i_original]; // Usando auxiliar para efetuar a troca
            imagem->pixel[i_original] = imagem->pixel[i_espelhado];
            imagem->pixel[i_espelhado] = aux;
        }
    }
}

bool espV_lista(dlist L) {
    dlist novaLista = new_list();  // Cria uma nova lista para armazenar os nomes modificados
    item current = L->first;
    while (current != NULL) {
        if (strlen(current->str) >= 4 && strcmp(current->str + strlen(current->str) - 4, ".pgm") == 0) {
            // Carrega a imagem do arquivo .pgm
            imgb imagem;
            if (carrega_imagem(current->str, &imagem)) {
                // Espelha a imagem verticalmente
                espelhar_verticalmente(&imagem);

                // Gera o nome do arquivo 
                char nome_espV[MAX_LIST_SIZE];
                sprintf(nome_espV, "espV_%s",current->str);
                // Adiciona o nome modificado à nova lista
                insertAt(novaLista, nome_espV, novaLista->last);

                // Salva a imagem no arquivo
                salva_imagem(nome_espV, &imagem);

                // Libera a memória da imagem
                libera_imagem(&imagem);

                printf("Imagem espelhada verticalmente e salva em %s\n", nome_espV);
            } else {
                fprintf(stderr, "Erro ao carregar imagem %s\n", current->str);
            }
        } else {
            fprintf(stderr, "O arquivo %s não possui extensão .pgm\n", current->str);
        }
        // avança o "contador"
        current = current->next;
    }

    // Libera a memória da nova lista
    del_lista(novaLista);
}