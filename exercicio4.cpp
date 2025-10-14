//Exercício 4 — Medindo tempo por thread
//Adapte o código do exercício anterior para:
//a) Medir e exibir o tempo total de execução.
//b) Medir e exibir o tempo gasto por cada thread.
//c) Mostrar quantas threads foram utilizadas no cálculo.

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

    // Variáveis para medir o tempo total da execução paralela.
    double inicio_total, fim_total;

    std::cout << "Iniciando a versao paralela com medidores individuais...\n\n";

    // Pega o tempo de "relógio de parede" antes de começar a região paralela.
    inicio_total = omp_get_wtime();

    // --- Início da Região Paralela ---
    // #pragma omp parallel: Abre a região que será executada por várias threads.
    // Tudo que está dentro das chaves {} será visto por todas as threads.
    #pragma omp parallel
    {
        // --- Código que CADA thread executa individualmente ---

        // Cada thread terá suas próprias variáveis para medir seu tempo.
        double inicio_thread, fim_thread;
        
        // Pega o tempo exato em que ESTA thread começou a trabalhar.
        inicio_thread = omp_get_wtime();
        
        // Cada thread descobre seu próprio ID e o número total de threads.
        int id = omp_get_thread_num();
        int total_threads = omp_get_num_threads();

        // #pragma omp for: Diz para as threads que já existem dividirem o loop abaixo entre si.
        // Ou seja, o trabalho pesado do 'for' é distribuído aqui.
        #pragma omp for schedule(static)
        for (int i = 0; i < TAMANHO; i++) {
            a[i] = (x[i] * x[i]) + (y[i] * y[i]) + (z[i] * z[i]);
        }

        // Pega o tempo exato em que ESTA thread terminou sua parte do trabalho.
        fim_thread = omp_get_wtime();

        // --- Impressão dos resultados individuais ---
        // #pragma omp critical: cria uma "fila" e garante que só uma thread pode entrar aqui por vez.
        // Isso evita que todas as threads tentem usar o 'cout' ao mesmo tempo e a saída vire uma bagunça.
        #pragma omp critical
        {
            // c) Mostra quantas threads foram utilizadas no cálculo (a partir da visão de cada thread)
            // b) E mostra o tempo gasto por esta thread específica.
            std::cout << "Thread " << id << " de " << total_threads 
                      << " gastou: " << fim_thread - inicio_thread << " segundos.\n";
        }
    } // --- Fim da Região Paralela ---

    // Pega o tempo de depois que TODAS as threads terminaram.
    fim_total = omp_get_wtime();

    std::cout << "\n"; // Só pra dar um espaço na saída.
    
    // a) Medir e exibir o tempo total de execução.
    std::cout << "Tempo TOTAL de execucao do bloco paralelo: " 
              << fim_total - inicio_total << " segundos.\n";

    // Fim do programa.
    return 0;
}