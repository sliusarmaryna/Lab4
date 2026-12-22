#include <stdio.h>
#include <stdlib.h>

//--------------------------------- Прототипи ----------------------------------------

void fill_int_array( unsigned int * uiptr, unsigned int size_of_array );
void fill_float_array( float * fptr, unsigned int size_of_array );

void print_int_array( const unsigned int * uiptr, unsigned int size_of_array );
void print_float_array( const float * fptr, unsigned int size_of_array );

unsigned int sum ( const unsigned int * uiptr, unsigned int size_of_array );
double product( const float * fptr, unsigned int size_of_array );

double mean_value( const unsigned int * A, unsigned int Size );
unsigned int find_min( const unsigned int * A, unsigned int Size );
float find_max( const float * B, unsigned int Size );

//---------------------------- Опис функції main() ----------------------------------------

int main()
{
    unsigned int * A;  // масив А
    float * B;         // масив В

    unsigned int Size;      // змінна для збереження розміру динамічного масиву
    unsigned int amount;    // змінна для збереження суми елементів масиву А
    double mult;            // змінна для збереження добутку елементів масиву В

    double average_value;   // змінна для збереження середнього значення масиву А
    unsigned int min_value; // змінна для збереження мінімального значення масиву А
    float max_value;        // змінна для збереження максимального значення масиву В

    printf("Enter size of array: ");
    scanf("%u", &Size);

    if( Size == 0 )
    {
        printf("Size must be greater than 0");
        exit(0);
    }

    A = (unsigned int *) calloc( Size, sizeof(unsigned int) );  // Виділення динамічної пам'яті для масиву А
    B = (float *) malloc( Size * sizeof *B );                   // Виділення динамічної пам'яті для масиву В

    if( A == NULL || B == NULL )                                // Перевірка, чи пам'ять була успішно виділена
    {
        printf("Memory has not been allocated");
        exit(0);
    }

    fill_int_array( A, Size );     // заповнення масиву А
    fill_float_array( B, Size );   // заповнення масиву В

    print_int_array( A, Size );       // виведення масиву А
    print_float_array( B, Size );     // виведення масиву В

    amount = sum( A, Size );
    mult = product( B, Size );

    printf("\n\nSum = %u", amount);
    printf("\nProduct = %.3lf", mult);

    average_value = mean_value( A, Size );
    min_value = find_min( A, Size );
    max_value = find_max( B, Size );

    printf("\n\nAverage value of array A = %.3lf", average_value);
    printf("\nMin value of array A = %u", min_value);
    printf("\nMax value of array B = %.3f", max_value);

    free(A);                                      // Звільнення динамічної пам'яті
    free(B);

    return 0;
}

//---------------------------------------- Опис Функцій ----------------------------------------

void fill_int_array( unsigned int * A, unsigned int Size )
{
    unsigned int j;

    for( j = 0; j < Size; j++ )
    {
        A[j] = Size - (j + 1);
    }
}

//--------------------------------------------------------------------------------------------------------

void fill_float_array( float * B, unsigned int Size )
{
    unsigned int j;

    for( j = 0; j < Size; j++ )
    {
        B[j] = 5.0 * j + 5.0;
    }
}

//--------------------------------------------------------------------------------------------------------

void print_int_array( const unsigned int * A, unsigned int Size )
{
    unsigned int j;

    printf("\n\nArray of UNSIGNED INT values:\n");

    for( j = 0; j < Size; j++ )
        printf("%5u", A[j] );
}

//--------------------------------------------------------------------------------------------------------

void print_float_array( const float * B, unsigned int Size )
{
    unsigned int j;

    printf("\n\nArray of FLOAT values:\n");

    for( j = 0; j < Size; j++ )
        printf("%7.2f", B[j] );
}

//--------------------------------------------------------------------------------------------------------

unsigned int sum (const unsigned int * A, unsigned int Size )
{
    unsigned int j, S;
    S = 0;

    for( j = 0; j < Size; j++ )
        S += A[j];
    return S;
}

//--------------------------------------------------------------------------------------------------------

double product(const float * B, unsigned int Size )
{
    unsigned int j;
    double M;
    M = 1.0;

    for( j = 0; j < Size; j++ )
        M *= B[j];
    return M;
}

//--------------------------------------------------------------------------------------------------------

double mean_value( const unsigned int * A, unsigned int Size )
{
    unsigned int j;
    double S = 0.0;

    for( j = 0; j < Size; j++ )
        S += A[j];

    return S / Size;
}

//--------------------------------------------------------------------------------------------------------

unsigned int find_min( const unsigned int * A, unsigned int Size )
{
    unsigned int j;
    unsigned int min = A[0];

    for( j = 1; j < Size; j++ )
    {
        if( A[j] < min )
            min = A[j];
    }

    return min;
}

//--------------------------------------------------------------------------------------------------------

float find_max( const float * B, unsigned int Size )
{
    unsigned int j;
    float max = B[0];

    for( j = 1; j < Size; j++ )
    {
        if( B[j] > max )
            max = B[j];
    }

    return max;
}
