//Exercício 3 — Expressão Vetorial
//Implemente a expressão: a[i] = x[i]^2 + y[i]^2 + z[i]^2 para vetores de tamanho 1.000.000.
//a) Faça a versão sequencial.
//b) Paralelize com #pragma omp parallel for schedule(static).
//c) Mostre o tempo total de execução em cada versão.

#include <iostream> // Pra usar o cout e mostrar os tempos
#include <vector>   // Pra usar os vetores (arrays espertos)
#include <omp.h>    // Pra usar o OpenMP e o medidor de tempo (omp_get_wtime)

// Onde o programa de fato começa.
int main() {
    
    // --- Preparando os vetores ---

    // Definindo o tamanho dos vetores. 1 milhão é um bom número pra ver a diferença.
    const int TAMANHO = 1000000;

    // Criando os vetores que a gente vai usar.
    // 'double' é um tipo que aceita números com casas decimais e números bem grandes.
    std::vector<double> a(TAMANHO); // Vetor onde vai ficar o resultado.
    std::vector<double> x(TAMANHO); // Vetor de entrada x.
    std::vector<double> y(TAMANHO); // Vetor de entrada y.
    std::vector<double> z(TAMANHO); // Vetor de entrada z.

    // Preenchendo os vetores x, y, z com alguns valores só pra ter com o que trabalhar.
    // Sem isso, eles estariam cheios de zeros.
    for (int i = 0; i < TAMANHO; i++) {
        x[i] = i * 1.0;
        y[i] = i * 2.0;
        z[i] = i * 3.0;
    }

    // Variáveis pra gente guardar o tempo de início e fim de cada cálculo.
    double inicio, fim;

    // --- a) Versão Sequencial ---

    std::cout << "Iniciando a versao sequencial...\n";
    
    // Pega o tempo de agora e guarda na variável 'inicio'.
    inicio = omp_get_wtime();

    // Loop for normal, vai de 0 até 999.999. Só uma thread faz esse trabalho todo.
    for (int i = 0; i < TAMANHO; i++) {
        // A conta que o exercício pediu: a[i] = x[i]^2 + y[i]^2 + z[i]^2
        // Fazer x[i] * x[i] é a mesma coisa que elevar ao quadrado.
        a[i] = (x[i] * x[i]) + (y[i] * y[i]) + (z[i] * z[i]);
    }
    
    // Pega o tempo de novo pra ver quando terminou.
    fim = omp_get_wtime();

    // Mostra na tela quanto tempo passou (fim - início).
    std::cout << "Tempo sequencial: " << fim - inicio << " segundos\n\n";

    // --- b) Versão Paralela ---

    std::cout << "Iniciando a versao paralela...\n";
    
    // Pega o tempo de início da versão paralela.
    inicio = omp_get_wtime();

    // OpenMP!
    // parallel for: divide as voltas do loop (iterações) entre as threads disponíveis.
    // schedule(static): define COMO o loop vai ser dividido.
    #pragma omp parallel for schedule(static)
    for (int i = 0; i < TAMANHO; i++) {
        // A conta é exatamente a mesma, mas agora várias threads fazem isso ao mesmo tempo.
        a[i] = (x[i] * x[i]) + (y[i] * y[i]) + (z[i] * z[i]);
    }

    // Pega o tempo final da versão paralela.
    fim = omp_get_wtime();
    
    // Mostra o tempo que a versão paralela demorou.
    std::cout << "Tempo paralelo (static): " << fim - inicio << " segundos\n";

    // Deu tudo certo, fim do programa.
    return 0;
}