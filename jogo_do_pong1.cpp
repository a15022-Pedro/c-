#include <iostream>
#include <windows.h> // Para controlar o cursor, velocidade e ler as setas do teclado

using namespace std;

// Dimensões do campo
const int LARGURA = 40;
const int ALTURA = 20;

// Posições e velocidades
int bolaX, bolaY;
int velBolaX, velBolaY;
int jogadorY;
int iaY;
int pontosJogador = 0, pontosIA = 0;


// Posiciona o cursor no terminal para evitar que o ecrã pisque
void moverCursor(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

// Esconde o cursor branco a piscar na consola
void esconderCursor() {
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &info);
}

void reiniciarBola() {
    bolaX = LARGURA / 2;
    bolaY = ALTURA / 2;
    velBolaX = (velBolaX > 0) ? -1 : 1; // Lança para o lado oposto
    velBolaY = (rand() % 2 == 0) ? 1 : -1;
}

void configurar() {
    esconderCursor();
    jogadorY = ALTURA / 2;
    iaY = ALTURA / 2;
    velBolaX = -1;
    reiniciarBola();
}

void desenhar() {
    moverCursor(0, 0);

    int nomeJogador;
    cout << "Qual e o nome que vc quer?";
    cin >> nomeJogador;

    // Parede superior
    for (int i = 0; i < LARGURA + 2; i++) cout << "#";
    cout << endl;

    for (int y = 0; y < ALTURA; y++) {
        for (int x = 0; x < LARGURA; x++) {
            if (x == 0) cout << "#"; // Parede esquerda

            // Desenhar a bola
            if (x == bolaX && y == bolaY) {
                cout << "O";
            }
            // Desenhar raquete do Jogador (esquerda, tamanho 3)
            else if (x == 2 && (y >= jogadorY - 1 && y <= jogadorY + 1)) {
                cout << "|";
            }
            // Desenhar raquete da IA (direita, tamanho 3)
            else if (x == LARGURA - 3 && (y >= iaY - 1 && y <= iaY + 1)) {
                cout << "|";
            }
            // Desenhar linha central
            else if (x == LARGURA / 2) {
                cout << ".";
            }
            else {
                cout << " ";
            }

            if (x == LARGURA - 1) cout << "#"; // Parede direita
        }
        cout << endl;
    }

    // Parede inferior
    for (int i = 0; i < LARGURA + 2; i++) cout << "#";
    cout << endl;

    // Placar e controlos
    cout << "Jogador: << nomeJogador << " << pontosJogador << "   |   Maquina: " << pontosIA << endl;
    cout << "Controlos: [SETA CIMA / BAIXO] Mover | [ESC] Sair" << endl;
}

void entrada() {
    // Verifica se a seta para cima está pressionada
    if ((GetAsyncKeyState(VK_UP) & 0x8000) && jogadorY > 1) {
        jogadorY--;
    }
    // Verifica se a seta para baixo está pressionada
    if ((GetAsyncKeyState(VK_DOWN) & 0x8000) && jogadorY < ALTURA - 2) {
        jogadorY++;
    }
    // Verifica se a tecla ESC foi pressionada para fechar o jogo
    if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) {
        exit(0);
    }
}

void logica() {
    // Mover a bola
    bolaX += velBolaX;
    bolaY += velBolaY;

    // Colisão com teto e chão
    if (bolaY <= 0 || bolaY >= ALTURA - 1) {
        velBolaY *= -1;
    }

    // Colisão com raquete do Jogador
    if (bolaX == 3 && (bolaY >= jogadorY - 1 && bolaY <= jogadorY + 1)) {
        velBolaX *= -1;
    }

    // Colisão com raquete da IA
    if (bolaX == LARGURA - 4 && (bolaY >= iaY - 1 && bolaY <= iaY + 1)) {
        velBolaX *= -1;
    }

    // Inteligência Artificial (segue a bola quando ela vai na direção dela)
    if (velBolaX > 0) {
        if (iaY < bolaY && iaY < ALTURA - 2) {
            iaY++;
        } else if (iaY > bolaY && iaY > 1) {
            iaY--;
        }
    }

    // Pontuação
    if (bolaX <= 0) {
        pontosIA++;
        reiniciarBola();
    } else if (bolaX >= LARGURA - 1) {
        pontosJogador++;
        reiniciarBola();
    }
}

int main() {

    configurar();
    while (true) {
        desenhar();
        entrada();
        logica();
        Sleep(50); // Controla a velocidade do jogo (menor = mais rápido)
    }
    return 0;
}
