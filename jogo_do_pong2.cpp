#include <iostream>
#include <windows.h>

using namespace std;

int main() {
    int bx = 15, by = 7, vx = 1, vy = 1; // Bola (posição e velocidade)
    int j = 7, ia = 7, pj = 0, pia = 0;  // Raquetes e pontos

    while (true) {
        system("cls"); // Limpa o ecrã
        cout << "Qual e o nome que vc quer?";
        cin >> pj;

        // Desenha o campo (30 largura x 15 altura)
        for (int y = 0; y < 15; y++) {
            for (int x = 0; x < 30; x++) {
                if (x == bx && y == by) cout << "O";
                else if (x == 1 && abs(y - j) <= 1) cout << "|";
                else if (x == 28 && abs(y - ia) <= 1) cout << "|";
                else cout << " ";
            }
            cout << endl;
        }
        cout << " " << pj << " | IA: " << pia << " (Use as SETAS para mover)\n";

        // Controlos com as setas do teclado
        if (GetAsyncKeyState(VK_UP) & 0x8000 && j > 1) j--;
        if (GetAsyncKeyState(VK_DOWN) & 0x8000 && j < 13) j++;

        // Movimento e colisões da bola
        bx += vx; by += vy;
        if (by <= 0 || by >= 14) vy = -vy;
        if (bx == 2 && abs(by - j) <= 1) vx = -vx;
        if (bx == 27 && abs(by - ia) <= 1) vx = -vx;

        // IA simples (segue a bola)
        if (ia < by && ia < 13) ia++;
        if (ia > by && ia > 1) ia--;

        // Pontuação
        if (bx <= 0) { pia++; bx = 15; by = 7; }
        if (bx >= 29) { pj++; bx = 15; by = 7; }

        Sleep(60);
}
}
