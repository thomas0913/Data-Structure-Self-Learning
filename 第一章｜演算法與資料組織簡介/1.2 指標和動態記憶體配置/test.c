#define MALLOC(p, s) \
    if (!((p) = malloc(s))) { \
        fprintf(stderr, "Insufficient memory"); \
        exit(EXIT_FAILURE); \
    }

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int *pi;
    float *pf;
    //pi =  malloc(sizeof(int));
    //pf =  malloc(sizeof(float));
    /*
    if ((pi = malloc(sizeof(int))) == NULL || (pf =  malloc(sizeof(float))) == NULL) {
        fprintf(stderr, "Insufficient memory");
        exit(EXIT_FAILURE);
    }
    */
    MALLOC(pi, sizeof(int));
    MALLOC(pf, sizeof(float));
    *pi = 1024;
    *pf = (float) 3.14;
    printf("an integer = %d, a float = %f\n", *pi, *pf);
    pf = malloc(sizeof(float));
    printf("an integer = %d, a float = %f\n", *pi, *pf);
    free(pi);
    free(pf);
}
