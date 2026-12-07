#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include "container.h"
#include "sortings.h"
#include "comparators.h"
#include "generation.h"

static double get_time_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000.0 + ts.tv_nsec / 1000000.0;
}

static Container* clone_container(const Container *src) {
    Container *dst = malloc(sizeof(Container));
    container_init(dst);
    int size = src->methods.get_size(src);
    for (int i = 0; i < size; i++) {
        Publication p = src->methods.get(src, i);
        dst->stack.push(dst, &p);
    }
    return dst;
}

static void free_containers(Container **arr, int count) {
    for (int i = 0; i < count; i++) {
        if (arr[i]) {
            arr[i]->methods.clear(arr[i]);
            free(arr[i]);
        }
    }
    free(arr);
}

static void run_benchmark(int n, int K, int M, const char *algo_name,
                          void (*sort_func)(Container *, Comparator, size_t)) {
    Comparator cmp = cmp_asc;
    size_t elem_size = sizeof(Publication);

    fprintf(stderr, "[INFO] %s sort, N=%d, повторений=%d, сортировок в блоке=%d\n",
            algo_name, n, K, M);


            







            
    fprintf(stderr, "  [1/2] Генерация базовых данных...\n");
    Container *base_c = malloc(sizeof(Container));
    container_init(base_c);
    generate_data_to_container(base_c, n);

    fprintf(stderr, "  [2/2] Замер приборной погрешности...\n");
    double *inst_means = malloc(K * sizeof(double));
    
    for (int j = 0; j < K; j++) {

        Container **copies = malloc(M * sizeof(Container*));
        for (int i = 0; i < M; i++) {
            copies[i] = clone_container(base_c);
        }
        

        double start = get_time_ms();
        for (int i = 0; i < M; i++) {
            sort_func(copies[i], cmp, elem_size);
        }
        double end = get_time_ms();
        inst_means[j] = (end - start) / M;
        

        free_containers(copies, M);
    }
    
    base_c->methods.clear(base_c);
    free(base_c);

    double inst_mean = 0.0;
    for (int j = 0; j < K; j++) inst_mean += inst_means[j];
    inst_mean /= K;

    double inst_var = 0.0;
    for (int j = 0; j < K; j++) {
        inst_var += (inst_means[j] - inst_mean) * (inst_means[j] - inst_mean);
    }
    double inst_stddev = sqrt(inst_var / (K - 1));
    free(inst_means);


    







    fprintf(stderr, "  [1/2] Замер случайной погрешности...\n");
    double *rand_means = malloc(K * sizeof(double));
    
    for (int j = 0; j < K; j++) {
        
        Container **rand_sets = malloc(M * sizeof(Container*));
        for (int i = 0; i < M; i++) {
            rand_sets[i] = malloc(sizeof(Container));
            container_init(rand_sets[i]);
            generate_data_to_container(rand_sets[i], n);
        }
        
        double start = get_time_ms();
        for (int i = 0; i < M; i++) {
            sort_func(rand_sets[i], cmp, elem_size);
        }
        double end = get_time_ms();
        rand_means[j] = (end - start) / M;
        
        free_containers(rand_sets, M);
    }

    double rand_mean = 0.0;
    for (int j = 0; j < K; j++) rand_mean += rand_means[j];
    rand_mean /= K;

    double rand_var = 0.0;
    for (int j = 0; j < K; j++) {
        rand_var += (rand_means[j] - rand_mean) * (rand_means[j] - rand_mean);
    }
    double rand_stddev = sqrt(rand_var / (K - 1));
    free(rand_means);







    double total_error = sqrt(inst_stddev * inst_stddev + rand_stddev * rand_stddev);

    printf("%d,%s,%.4f,%.4f,%.4f,%.4f\n", n, algo_name, rand_mean,
           inst_stddev, rand_stddev, total_error);
    fprintf(stderr, "[INFO] Завершено: среднее=%.4f мс, Δ_приб=%.4f, Δ_случ=%.4f, Δ_общ=%.4f мс\n\n",
            rand_mean, inst_stddev, rand_stddev, total_error);
}

int main(void) {
    printf("N,Algorithm,Mean_ms,Inst_Error,Rand_Error,Total_Error\n");

    int sizes_cocktail[] = {100, 500, 1000, 2000};
    int sizes_quick[] = {100, 500, 1000, 5000, 10000, 20000};
    int K = 10;
    int M = 30;

    printf("# Cocktail Sort Benchmark\n");
    for (size_t i = 0; i < sizeof(sizes_cocktail)/sizeof(sizes_cocktail[0]); i++) {
        run_benchmark(sizes_cocktail[i], K, M, "cocktail", cocktail_sort);
    }

    printf("# Quick Sort Benchmark\n");
    for (size_t i = 0; i < sizeof(sizes_quick)/sizeof(sizes_quick[0]); i++) {
        run_benchmark(sizes_quick[i], K, M, "quick", quick_sort);
    }

    return 0;
}