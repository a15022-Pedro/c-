#include <iostream>
using namespace std;

int main() {
    int vetor[100];
    int numero;
    int i = 0;
    int soma = 0;


    do {
        cout << "Diga um numero (0 para terminar): ";
        cin >> numero;

        if (numero != 0) {
            vetor[i] = numero;
            i++;
        }
    } while (numero != 0);


    for (int j = 0; j < i; j++) {
        soma = soma + vetor[j];
    }


    cout << "A soma dos numeros e: " << soma << endl;

    return 0;
}
