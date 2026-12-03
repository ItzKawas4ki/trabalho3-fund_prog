// Fellipe, Guilherme e Pablo
#include <stdlib.h>
#include "trabalho3.h"

typedef struct {
    int x;
    int y;
} Ponto;

Imagem3C* reduzImg(Imagem3C* img, float fator);
Imagem1C* comparaImg(Imagem3C* img1, Imagem3C* img2);
Imagem1C* filtraImg(Imagem1C* img, int tolerancia);
Imagem3C* floodFill(Imagem1C* img);

int contaVeiculos (Imagem3C* img, Imagem3C* bg, int contagem [N_TIPOS_DE_VEICULOS]){
    Imagem1C* comparada = comparaImg(img, bg);
    Imagem1C* filtrada = filtraImg(comparada, 25);
    floodFill(filtrada);

    return 0;
}

Imagem1C* comparaImg(Imagem3C* img1, Imagem3C* img2){
    // Objetivo: comparar duas imagens e dar uma nota 0-100 de quo parecidas elas são
    Imagem1C* comp = criaImagem1C(img1->largura, img1->altura);

    for(int row = 0; row < comp->altura; row++){
        for(int col = 0; col < comp->largura; col++){
            int avgPixel = (abs(img1->dados[0][row][col] - img2->dados[0][row][col])
                + abs(img1->dados[1][row][col] - img2->dados[1][row][col])
                + abs(img1->dados[2][row][col] - img2->dados[2][row][col])) / 3;

            comp->dados[row][col] = avgPixel;
        }
    }

    salvaImagem1C(comp, "atchim.bmp");

    return comp;
}

Imagem1C* filtraImg(Imagem1C* img, int tolerancia){
    Imagem1C* filtrada = criaImagem1C(img->largura, img->altura);

    for(int row = 0; row < img->altura; row++){
        for(int col = 0; col < img->largura; col++){
            filtrada->dados[row][col] = img->dados[row][col] < tolerancia ? 0 : 255;
        }
    }

    salvaImagem1C(filtrada, "achooo.bmp");

    free(img);

    return filtrada;
}

Imagem3C* floodFill(Imagem1C* img){
    Imagem3C* cores = criaImagem3C(img->largura, img->altura);

    for(int i = 0; i < img->altura; i++){
        for(int j = 0; j < img->largura; j++){
            if(img->dados[i][j] == 255){
                cores->dados[2][i][j] = 255;
            }
        }
    }

    salvaImagem3C(cores, "azul.bmp");

    return cores;
}
