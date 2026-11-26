//
//  main.c
//  Estrutura de Dados 1-
//
//  Created by Anna Clara Dias Cardoso
//

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include<unistd.h>

void InsertionSort(int *vetor, int n) {
    for (int i = 1; i < n; ++i) {
        int keyatual = vetor[i]; // O elemento atual a ser posicionado
        int j = i - 1;

        //Move os elementos que sao maiores que a chave para uma posicao a frente
        //Usar apenas '>' garante a estabilidade do algoritmo
        while (j >= 0 && vetor[j] > keyatual) {
            vetor[j + 1] = vetor[j];
            --j;
        }
        //Insere a chave na sua posicao correta
        vetor[j + 1] = keyatual;
    }
}

void BubbleSort(int *vetor, int n) {
    int i, j, aux;
    
    for (i = 0; i < n - 1; ++i) {
        //O loop interno vai ate n - i - 1 porque os ultimos elementos ja estao ordenados
        for (j = 0; j < n - i - 1; ++j) {
            
            //Se o elemento atual for maior que o proximo, eles trocam de lugar
            //Usar apenas '>' garante a estabilidade (elementos iguais nao trocam)
            if (vetor[j] > vetor[j + 1]) {
                aux = vetor[j];
                vetor[j] = vetor[j + 1];
                vetor[j + 1] = aux;
            }
        }
    }
}

void SelectionSort(int *vetor, int n){
    int i, j, menor, aux;
    
    for(i=0; i< n-1; ++i){
        menor = i;
    
        for (j = i + 1; j < n; j++) {

                if (vetor[j] < vetor[menor]) {
                    menor = j;
                }
        }
        if(menor!=i){
            aux = vetor[i];
            vetor[i] = vetor[menor];
            vetor[menor] = aux;
        }
    }
}

void MergeSort(int *vetor, int inicio, int meio, int fim, int *vetoraux){
    int i = inicio; //Parte esquerda
    int j = meio + 1; //Parte direita do vetor
    int k = inicio; //Eh o inicio do vetor temporario
    
    while(i <= meio && j <= fim){
        if(vetor[i] <= vetor[j]){ //Se os elementos da parte esquerda forem menores
            vetoraux[k++] = vetor[i++]; //O inicio do auxiliar recebe a parte esquerda
        }
        else{ //Se os lementos da parte direita forem menores
            vetoraux[k++] = vetor[j++]; //O inicio do vetor auxiliar recebe a parte direita
        }
    }
    
    while(i <= meio){
        vetoraux[k++] = vetor[i++]; //Se sobrarem elementos do lado esquerdo, eles sao copiados no auxiliar
    }
    
    while(j <= fim){
        vetoraux[k++] = vetor[j++]; //Se sobrarem elementos do lado direito, eles sao copiados no auxiliar
     }
     
     for(i = inicio; i <= fim; ++i){ //Aqui eh utilizada a variavel i, porque ela nn tem fim limitado e considera o inicio. A variavel j se inicia a partir do meio
         vetor[i] = vetoraux[i]; //Assim, o vetor auxiliar sera copiado no vetor
    }
}

void MergeSort_Mescla(int *vetor, int inicio, int fim, int *vetoraux){
    if(inicio < fim){
        int meio = inicio + (fim-inicio) / 2;
        
        MergeSort_Mescla(vetor, inicio, meio, vetoraux); //Divide a parte esquerda
        MergeSort_Mescla(vetor, meio + 1, fim, vetoraux); //Divide a parte direita
        MergeSort(vetor, inicio, meio, fim, vetoraux); //Mescla essas partes
    }
}

void trocar(int *a, int *b){ //Mesma implementacao do bubble, vai servir quando precisarmos fazer a troca entre os numeros
    int temp = *a;
    *a = *b;
    *b = temp;
}

int particionarQuick(int *vetor, int baixo, int alto){
    int pivo = vetor[alto];
    int i = baixo - 1;
    
    for(int j = baixo; j <= alto-1; j++){
        if(vetor[j]<pivo){
            i++;
            trocar(&vetor[i], &vetor[j]);
        }
    }
    trocar(&vetor[i+1], &vetor[alto]); //O pivo que estava marcado com o indice alto eh guardado como indice i+1, ou seja, o proximo apos os menores
    return (i+1); //Valor retornado para deixar marcado o "meio" e haver a ordenacao a direita e a esquerda dele
}

void QuickSort(int *vetor, int baixo, int alto){
    if(baixo<alto){
        int indice_pivo = particionarQuick(vetor, baixo, alto);
        
    QuickSort(vetor, baixo, indice_pivo - 1);
    QuickSort(vetor, indice_pivo + 1, alto);
    }
}

void criarHeap(int *vetor, int n, int i){
    int maior = i;
    int esquerda = 2*i+1;
    int direita = 2*i+2;
    
    if(esquerda < n && vetor[esquerda] > vetor[maior]){
        maior = esquerda;
    }
    
    if(direita < n && vetor[direita] > vetor[maior]){
        maior = direita;
    }
    
    if(maior != i){
        trocar(&vetor[i], &vetor[maior]);
        criarHeap(vetor, n, maior);
    }
}

void HeapSort(int *vetor, int n) {
    //Constroi o Heap reorganizando o vetor
    for (int i = n / 2 - 1; i >= 0; i--) {
        criarHeap(vetor, n, i);
    }

    //Extrai um a um os elementos do heap
    for (int i = n - 1; i > 0; i--) {
        //Move a raiz atual (maior elemento) para o final
        trocar(&vetor[0], &vetor[i]);

        //Chama o heapify na arvore reduzida
        criarHeap(vetor, i, 0);
    }
}

void CountingSort(int *vetor, int n) {
    //Como o valor máximo no gerador eh 1,000,000, define o maximo como 1,000,000
    int max = 1000000;
    
    //Aloca o vetor de contagem (frequencia que o numero aparece)
    int *contador = (int *) calloc(max + 1, sizeof(int));
    if (contador == NULL) {
        printf("Erro de memoria para o Counting Sort!\n");
        return;
    }
    
    //Conta a frequencia de cada numero no vetor original
    for (int i = 0; i < n; i++) {
        contador[vetor[i]]++;
    }
    
    //Reconstroi o vetor ordenado usando o vetor contador
    int indice = 0;
    for (int i = 0; i <= max; i++) {
        while (contador[i] > 0) { //Enquanto o numero tiver aparecido pelo menos uma vez
            vetor[indice++] = i; //A posicao recebe aquele numero e o indice passa para a proxima posicao
            contador[i]--; //Decrementa o contador para ver quantas vezes mais ele foi encontrado no vetor
        }
    }
    
    //Libera a memoria alocada para a contagem
    free(contador);
}

//Funcao para encontrar o maior valor (para saber a quantidade de casas decimais, sendo do Radix)
int obterMaximo(int *vetor, int n) {
    int max = vetor[0];
    for (int i = 1; i < n; i++) {
        if (vetor[i] > max)
            max = vetor[i];
    }
    return max;
}

void CountingAux(int *vetor, int n, int exp) { //exp eh o expoente de 10 (10ˆ1 = 10)
    int *saida = (int *) malloc(n * sizeof(int));
    int contador[10] = {0}; //Contador adaptado para o radix, ja que vai considerar apenas as unidades. Sendo iniciado em zero

    if (saida == NULL) {
        printf("Erro de memoria no Radix Sort!\n");
        return;
    }

    //Conta a frequencia dos digitos na posição exp (unidade, dezena, centena...)
    for (int i = 0; i < n; i++) {
        contador[(vetor[i] / exp) % 10]++;
    }

    //Acumula as contagens para saber as posicoes exatas no vetor de saida
    for (int i = 1; i < 10; i++) {
        contador[i] += contador[i - 1];
    }

    //Constroi o vetor saida de tras para frente
    for (int i = n - 1; i >= 0; i--) {
        saida[contador[(vetor[i] / exp) % 10] - 1] = vetor[i];
        contador[(vetor[i] / exp) % 10]--;
    }

    //Copia os elementos ordenados de volta para o vetor original
    for (int i = 0; i < n; i++) {
        vetor[i] = saida[i];
    }

    free(saida);
}

//Funcao principal do Radix Sort
void RadixSort(int *vetor, int n) {
    //Encontra o maior numero para saber o numero de digitos
    int m = obterMaximo(vetor, n);

    //Aplica o counting sort para cada digito (unidade, dezena, centena...)
    for (int exp = 1; m / exp > 0; exp *= 10) { //exp eh multiplicado por 10 para que seja unidade, dezena, centena ou milhar
        CountingAux(vetor, n, exp);
    }
}

//Estrutura que representa cada balde
typedef struct {
    int quantidade;
    int capacidade;
    int *valores;
} Balde;

//Funcao auxiliar que ordena os elementos dentro de cada balde
void InsertionSortBalde(int *vetor, int n) {
    for (int i = 1; i < n; i++) {
        int chave = vetor[i];
        int j = i - 1;
        while (j >= 0 && vetor[j] > chave) {
            vetor[j + 1] = vetor[j];
            j--;
        }
        vetor[j + 1] = chave;
    }
}

void BucketSort(int *vetor, int n) {
    if (n <= 0) return; //Caso o vetor esteja vazio

    //Descobre o valor maximo para calcular o intervalo de cada balde (o balde vai carregar valores de x valor a y valor)
    int max = vetor[0];
    for (int i = 1; i < n; i++) {
        if (vetor[i] > max) max = vetor[i];
    }

    //Define uma quantidade de baldes proporcional ao tamanho do vetor
    int numBaldes;
    if (n >= 10) {
        numBaldes = n / 10; //Se o vetor tiver 10 ou mais elementos, cria n/10 baldes
    } else {
        numBaldes = 1; //Se tiver menos de 10, cria apenas 1 balde
    }
    
    Balde *baldes = (Balde *) malloc(numBaldes * sizeof(Balde));

    //Inicializa cada balde
    for (int i = 0; i < numBaldes; i++) { //for para passar por todos os baldes
        baldes[i].quantidade = 0; //Balde comeca vazio
        baldes[i].capacidade = 16; //Capacidade inicial
        baldes[i].valores = (int *) malloc(baldes[i].capacidade * sizeof(int)); //Multiplicacao para guardar a quantidade de inteiros igual a capacidade
    }

    //Coloca os elementos nos baldes corretos
    for (int i = 0; i < n; i++) {
        //Formula para descobrir em qual balde o numero cai
        int indice = (int)(((long long)vetor[i] * numBaldes) / (max + 1));

        //Se o balde encher, dobra a capacidade dele com realloc
        if (baldes[indice].quantidade == baldes[indice].capacidade) {
            baldes[indice].capacidade *= 2;
            baldes[indice].valores = (int *) realloc(baldes[indice].valores, baldes[indice].capacidade * sizeof(int)); //o realloc pega o endereco onde estao os numeros do balde e aumenta a capacidade em 2 vezes, alem da multiplicacao para caber int. Assim, o endereco sera atualizado
        }

        baldes[indice].valores[baldes[indice].quantidade++] = vetor[i]; //Valor do vetor eh colocado no balde e a qauntidade aumenta para o proximo numero ir para a proxima posicao
    }

    //Ordena cada balde individualmente e devolve os valores para o vetor original
    int pos = 0;
    for (int i = 0; i < numBaldes; i++) {
        if (baldes[i].quantidade > 0) {
            InsertionSortBalde(baldes[i].valores, baldes[i].quantidade);
            
            for (int j = 0; j < baldes[i].quantidade; j++) {
                vetor[pos++] = baldes[i].valores[j];
            }
        }
        //Libera a memoria interna de cada balde
        free(baldes[i].valores);
    }

    // Libera o vetor de baldes
    free(baldes);
}

int main() {
    clock_t inicio, fim;
    double tempo;
    int i, tamanho = 1000000;
    int *vetor, *vetorcopia, op = -1;
    
    //Alocacao Dinamica
    vetor = (int *) malloc(tamanho * sizeof(int));
    vetorcopia = (int *) malloc(tamanho *sizeof(int));
    
    if(vetor == NULL || vetorcopia == NULL) {
        printf("Erro: Memoria insuficiente!\n");
        return 1;
    }
     //Inicializa o gerador aleatorio
    srand(time(NULL));

    //Gera os numeros aleatorios (0 a 1,000,000)
    for(i = 0; i < tamanho; ++i) {
        vetor[i] = rand() % 1000001;
    }
    //Exibe o vetor original gerado
    printf("Vetor original (Desordenado):\n");
    for(i = 0; i < tamanho; ++i) {
        printf("%d ", vetor[i]);
    }
    
    printf("\n\n");
    
    while(op != 0){
        printf("\nEscolha o metodo de ordenacao:\n1 - Insertion Sort\n2 - Bubble Sort\n3 - Selection Sort\n4 - Merge Sort\n5 - Quick Sort\n6 - Heap Sort\n7 - Counting Sort\n8 - Radix Sort\n9 - Bucket Sort\n0 - Sair\nDigite sua opcao: ");
        scanf("%d", &op);
         
        if (op == 0) {
            printf("Encerrando programa...\n");
            break;
        }
        
        for(i = 0; i < tamanho; ++i){
            vetorcopia[i] = vetor[i];
        }
        
        inicio = clock(); //Inicia contagem do tempo
    
        switch (op){
            case 1:
                InsertionSort(vetorcopia, tamanho);
                break;
            case 2:
                BubbleSort(vetorcopia, tamanho);
                break;
            case 3:
                SelectionSort(vetorcopia, tamanho);
                break;
            case 4:
                //Aloca o vetor temporario auxiliar necessario para o Merge Sort
                int *vetoraux = (int *) malloc(tamanho * sizeof(int));
                
                if(vetoraux != NULL){
                MergeSort_Mescla(vetorcopia, 0, tamanho - 1, vetoraux);
                free(vetoraux);
                }
                break;
            case 5:
                QuickSort(vetorcopia, 0, tamanho - 1);
                break;
            case 6:
                HeapSort(vetorcopia, tamanho);
                break;
            case 7:
                CountingSort(vetorcopia, tamanho);
                break;
            case 8:
                RadixSort(vetorcopia, tamanho);
                break;
            case 9:
                BucketSort(vetorcopia, tamanho);
                break;
            default:
                printf("Opcao invalida!\n");
                continue; //Serve para que volte para o inicio do while sem executar o que vem depois
        }
    
         fim = clock(); //Termina contagem de tempo

        //Exibe o vetor ordenado
        printf("Vetor ordenado:\n");
        for (int i = 0; i < tamanho; ++i) {
            printf("%d ", vetorcopia[i]);
        }
        printf("\n");
    
        tempo = (double) (fim - inicio) / CLOCKS_PER_SEC; //Calcula o tempo de ordenacao
    
        printf("Tempo de ordenacao: %.6f segundos\n", tempo); //Exibe o tempo de ordenacao

    }
    
    //Libera a memoria alocada
    free(vetor);
    free(vetorcopia);
    
    return 0;
}

