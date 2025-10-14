//Exercício 2 — Paralelizando um for simples
//a) Crie um vetor v de tamanho 100 e inicialize todos os elementos com o valor 1.
//b) Escreva um loop sequencial que soma todos os elementos.
//c) Refaça o loop com #pragma omp parallel for reduction(+:soma).
//d) Compare os resultados e explique por que a diretiva reduction é necessária.
//O reduction(+:soma_paralela) é super importante porque ele evita um problema chamado "condição de corrida" (race condition)

// Incluindo as bibliotecas que a gente vai precisar.
#include <iostream> // Pra usar o 'cout' e mostrar o resultado.
#include <vector>   // Pra usar o std::vector, que é um array mais esperto.
#include <omp.h>    // A biblioteca do OpenMP, pra fazer a parte paralela.

// Onde o programa começa.
int main() {

    // --- a) Preparando o vetor ---
    
    // Definindo o tamanho do nosso vetor.
    int tamanho = 100;
    
    // O std::vector é tipo um array que gerencia a memória sozinho.
    // Aqui é criado o vetor 'v' com 100 posições, e já bota o número 1 em todas elas.
    std::vector<int> v(tamanho, 1);

    // --- b) Soma do jeito normal (sequencial) ---

    // Usando 'long long' pra ter certeza que a soma cabe na variável, mesmo se for grande.
    long long soma_sequencial = 0; 
    
    std::cout << "--- Calculando a soma sequencial... ---\n";
    // Loop 'for' normalzinho, passando por cada elemento do vetor, um por um.
    for (int i = 0; i < tamanho; i++) {
        // Pega o valor na posição v[i] e adiciona na nossa variável de soma.
        soma_sequencial += v[i];
    }
    
    // Mostra o resultado final da soma sequencial. Esse é nosso "gabarito".
    std::cout << "Resultado da soma sequencial: " << soma_sequencial << "\n\n";

    // --- c) Soma do jeito paralelo com OpenMP ---

    long long soma_paralela = 0; // Começa em zero também.

    std::cout << "--- Calculando a soma paralela... ---\n";
    // Essa é a diretiva que vai paralelizar o 'for'.
    // 'parallel for' diz pro OpenMP dividir as voltas do loop entre as threads.
    // 'reduction(+:soma_paralela)' é a parte mais importante aqui (questão d).
    #pragma omp parallel for reduction(+:soma_paralela)
    for (int i = 0; i < tamanho; i++) {
        // Cada thread vai pegar uma parte do loop e somar na sua própria "cópia" da variável.
        soma_paralela += v[i];
    }

    // Mostra o resultado final da soma paralela.
    std::cout << "Resultado da soma paralela: " << soma_paralela << "\n";
    
    // Fim do programa.
    return 0;
}