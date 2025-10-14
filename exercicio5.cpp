//Exercício 5 — Escalonamento
//Use novamente o cálculo de a[i] = x[i]^2 + y[i]^2 + z[i]^2, mas:
//a) Execute com schedule(static) e schedule(dynamic, 1000).
//b) Compare os tempos em diferentes quantidades de threads (2, 4, 8).
//c) Explique em quais situações static e dynamic são mais adequados.
//c) Em quais situações static e dynamic são mais adequados? A escolha do escalonamento depende do tipo de trabalho que seu loop for está fazendo.

#include <iostream> // Pra usar o cout
#include <vector>   // Pra usar os vetores
#include <omp.h>    // Pra usar o OpenMP e as funções de tempo

// Início do programa
int main() {
    
    // --- Preparando os vetores ---
    const int TAMANHO = 1000000;
    std::vector<double> a(TAMANHO);
    std::vector<double> x(TAMANHO, 1.5);
    std::vector<double> y(TAMANHO, 2.5);
    std::vector<double> z(TAMANHO, 3.5);

    // Variáveis pra medir o tempo.
    double inicio, fim;

    // Antes de começar, vamos descobrir e mostrar com quantas threads estamos rodando.
    // omp_get_max_threads() pega o número que foi definido na variável de ambiente.
    int num_threads = omp_get_max_threads();
    std::cout << "Rodando com " << num_threads << " threads...\n\n";

    // --- Executando com schedule(static) ---

    std::cout << "--- Testando com schedule(static) ---\n";
    inicio = omp_get_wtime(); // Marca o tempo de início

    // schedule(static): divide o trabalho em pedaços iguais, uma vez só, no começo.
    #pragma omp parallel for schedule(static)
    for (int i = 0; i < TAMANHO; i++) {
        a[i] = (x[i] * x[i]) + (y[i] * y[i]) + (z[i] * z[i]);
    }

    fim = omp_get_wtime(); // Marca o tempo de fim
    std::cout << "Tempo (static): " << fim - inicio << " segundos.\n\n";

    // --- a) Executando com schedule(dynamic, 1000) ---
    
    std::cout << "--- Testando com schedule(dynamic, 1000) ---\n";
    inicio = omp_get_wtime(); // Marca o tempo de início

    // schedule(dynamic, 1000): divide o trabalho em "pacotinhos" de 1000.
    // A thread que termina seu pacote pega o próximo que estiver disponível.
    #pragma omp parallel for schedule(dynamic, 1000)
    for (int i = 0; i < TAMANHO; i++) {
        a[i] = (x[i] * x[i]) + (y[i] * y[i]) + (z[i] * z[i]);
    }

    fim = omp_get_wtime(); // Marca o tempo de fim
    std::cout << "Tempo (dynamic, 1000): " << fim - inicio << " segundos.\n";

    return 0;
}