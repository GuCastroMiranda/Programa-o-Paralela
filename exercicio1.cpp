//Exercício 1 — “Hello World” Paralelo
//a) Crie uma região paralela com #pragma omp parallel.
//b) Cada thread deve imprimir uma mensagem indicando seu número (omp_get_thread_num()) e o total de threads (omp_get_num_threads()).
//c) Configure o programa para rodar com 4 threads.


// Necessário pra poder usar o 'cout' e mostrar coisas na tela.
#include <iostream>

// Essa é a biblioteca do OpenMP, sem ela nada de paralelo funciona.
#include <omp.h>

// Aqui começa o programa.
int main() {

    // Essa é a "mágica" do OpenMP. O código dentro dessas chaves
    // vai ser rodado por várias threads ao mesmo tempo.
    #pragma omp parallel
    {
        // Variável criada pra guardar o número da thread e outra pro total.
        // Cada thread vai ter a sua própria cópia dessas variáveis.
        int thread_id;
        int total_threads;

        // Essa função pega o ID da thread atual (começando em 0).
        thread_id = omp_get_thread_num();

        // E essa aqui pega quantas threads estão rodando no total.
        total_threads = omp_get_num_threads();

        // Agora imprime a mensagem na tela com as informações que pegamos.
        // O '\n' no final é pra pular uma linha e não ficar tudo junto.
        std::cout << "Opa! Sou a thread " << thread_id << " de um total de " << total_threads << ".\n";

    } // Fim da parte que roda em paralelo.

    // Fim do programa, deu tudo certo.
    return 0;
}