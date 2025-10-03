#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>
#include <math.h>


typedef struct grafo{
    int numno;
    int **arestas;
} grafo;

grafo *criar_grafo(int numnos){
    grafo *g = malloc(sizeof(*g));
    if(g == NULL){
        return NULL;
    }

    g->numno = numnos;

    g->arestas = calloc(sizeof(int*), g->numno);
    if(g->arestas == NULL){
        free(g);
        return NULL;
    }

    for(int i=0; i < g->numno; i++){
        g->arestas[i] = calloc(sizeof(int),g->numno);
        if(g->arestas[i] == NULL){
            destruir_grafo(g);
            return NULL;
        }
    }

    return g;
}

void destruir_grafo(grafo* g){
    if(g->arestas == NULL){
        return;
    }

    for (int i=0; i < g->numno; i++){
        if(g->arestas[i] != NULL){
            free(g->arestas[i]);
        }
    }

    free(g->arestas);
    free(g);
}

void printar_grafo(grafo *g){
    printf("grafo \n");

    for (int de=0; de < g->numno; de++){
        for(int para=0; para < g->numno; para++){
            if(g->arestas[de][para]){
                printf("%c -> %c : %d\n", de, para, g->arestas[de][para]);
            }
        }
    }
    printf("\n");
}

int tem_aresta(grafo *g, unsigned int de_no, unsigned int para_no){
    assert(g!=NULL);
    assert(de_no < g->numno);
    assert(para_no < g->numno);

    return g->arestas[de_no][para_no];
}

bool adicionar_aresta(grafo *g, unsigned int de_no, unsigned int para_no, int dist){
    assert(g!=NULL);
    assert(de_no < g->numno);
    assert(para_no < g->numno);

    if(tem_aresta(g, de_no, para_no)){
        return 0;
    }

    g->arestas[de_no][para_no] = dist;
    g->arestas[para_no][de_no] = dist;
    return true;
}

void AEstrela(grafo *g, int ini, int fim){
    int caminho[3][7] = { { 65,66,67,68,69,70,71 },
                          { 0, 0, 0, 0, 0, 0, 0  },
                          { 0, 0, 0, 0, 0, 0, 0  } }, visitado[7]={0},aux=72 ,aux2=72, percorreu=0, result[7]={0}, cont=6;

    int estimativa[2][7] = { { 65,66,67,68,69,70,71 },
                             { 16,13,15, 7,10,10, 0 } };

    while(percorreu!=7){
          for(int i=65;i<g->numno;i++){
            //verifica se existe aresta
            if(g->arestas[ini][i]!=0){
                //verifica se ja foi visitado
                if(visitado[i-65]==0){
                    for(int j=0; j < 7; j++){
                        // procura no na matrix de caminho
                        if(caminho[0][j]==i){
                            //verifica se ja foi adicionado algum dado sobre o caminho
                            if(caminho[1][j]==0){
                                //se nao, adiciona o peso da aresta + estimativa
                                if(ini==65){
                                    caminho[1][i-65] = estimativa[1][i-65] + caminho[1][ini-65] + g->arestas[ini][i];
                                }else{
                                    caminho[1][i-65] = (estimativa[1][i-65] + caminho[1][ini-65] + g->arestas[ini][i]) - estimativa[1][ini-65];
                                }
                                // marca no de onde veio
                                caminho[2][i-65] = ini;
                                break;
                                //se já tiver dados, verifica se caminho atual é menor
                            }else if(((estimativa[1][i-65] + caminho[1][ini-65] + g->arestas[ini][i]) - estimativa[1][ini-65]) < caminho[1][j]){
                                //se for, adiciona a soma do peso, estimativa e caminho de onde veio
                                caminho[1][j] = (estimativa[1][i-65] + caminho[1][ini-65] + g->arestas[ini][i]) - estimativa[1][ini-65];
                                // marca no de onde veio
                                caminho[2][i-65] = ini;
                                break;
                            }
                        }
                        //break;
                    }
                }
            }
          }

        // marca no visitado como verificado
        visitado[ini-65]=1;

        for(int i=0; i < 7; i++){
            //verifica qual sera o proximo no
           if(caminho[1][i] < aux && visitado[i]!=1){
                if(caminho[1][i]!=0 && g->arestas[ini][i+65]){
                    aux = caminho[1][i];
                    aux2 = caminho[0][i];
                }
            }
        }

        ini=aux2;
        aux=72;
        aux2=aux;

        //verifica se todos os nos foram visitados
        for(int i=0;i<7;i++){
            if(visitado[i]==1){
                percorreu++;
            }
        }

        //se n foram, reinicia variavel
        if(percorreu!=7){
            percorreu=0;
        }
    }

    aux=71;

    while(cont!=0){
        result[cont] = caminho[0][aux-65];
        aux = caminho[2][aux-65];
        cont--;
    }

    printf("o caminho eh:\n");
    for(int i=0;i<7;i++){
        if(result[i]!=0){
            printf("%c ", result[i]);
        }
    }
}

int main()
{
    grafo *g1 = criar_grafo(72);


    /*codigo ansi usado para representar as letras
    A=65 , B=66, C=67, etc.*/

    adicionar_aresta(g1, 65, 66, 8);
    adicionar_aresta(g1, 65, 67, 3);
    adicionar_aresta(g1, 65, 68, 16);
    adicionar_aresta(g1, 66, 68, 8);
    adicionar_aresta(g1, 66, 69, 7);
    adicionar_aresta(g1, 67, 68, 14);
    adicionar_aresta(g1, 67, 70, 6);
    adicionar_aresta(g1, 68, 69, 5);
    adicionar_aresta(g1, 68, 71, 10);
    adicionar_aresta(g1, 68, 70, 6);
    adicionar_aresta(g1, 69, 71, 15);
    adicionar_aresta(g1, 70, 71, 17);


    AEstrela(g1,65,71);

    destruir_grafo(g1);

}
