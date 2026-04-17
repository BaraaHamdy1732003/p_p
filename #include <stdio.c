#include
#include <stdio.h>
#include <stdlib.h>

#define ARRAY_LEN 100

void dadd(const double *x , const double *y , const double *z , size_t len)
{
    for(size_t i = 0; i< len ;i++){
        z[i]= x[i] +z[i];
    }
}


void *checkalloc(size_t count , size_t elment_size , bool clear_memory){
    size_t memory_size;
    if(ckd_mul(&memory_size, count , elment_size))
        die("memory allocation error: size __overflow");

        void *memeory = clear_memory ? calloc(count, elment_size)
        ? malloc (memory_size);
}

int main (int argc , char **)
{
/*int x = 10;
int *p = &x;
*p = 20;
printf("%d", x);

return EXIT_SUCCESS;
const int C = 100;*/

    double *x = malloc(ARRAY_LEN * sizeof(double));
    if ( x == nullptr)
        return EXIT_FAILURE;

    double *y = malloc(ARRAY_LEN * sizeof(double));
    double *z = malloc(ARRAY_LEN * sizeof(double));

    for(size_t i = 0; i< ARRAY_LEN;i++){

        x[i] = i;
        y[i]= i + 1;

    }
    dadd (x,y,z,ARRAY_LEN);

    for(size_t i = 0;i <ARRAY_LEN ;i++){
        printf("x[i] = %f,y[i] = %f,z[i] = %f")
    }
    return 


}