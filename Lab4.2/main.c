#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>

int ** memory_allocation(int rows, int cols);
void clearMemory(int ** matrix, int rows);
void print_matrix(int ** matrix, int rows, int cols, const char * name);
void fill_matrix(int ** matrix, int rows, int cols, const char * name);
void max_min(int ** A, int n_a, int * max_a, int * min_a);
int ** transpose_b(int ** B, int n_b, int m_b);
int ** mult_a_b(int ** B, int n_b, int m_b, int ** A, int n_a);
void bubble_sort(int * arr, int size);
void sort_matrix_A(int ** A, int rows, int cols);
void sum_rows_cols(int ** A, int n_a, int ** B, int n_b, int m_b);

int main()
 {
    srand((unsigned int)time(NULL));

    const int na = 2;
    int nb = 2;            // Кількість рядків B має дорівнювати стовпцям A для множення
    int mb;                // Кількість стовпців B обирається довільно
    int choice;

    do
    {
     printf("Enter number of columns for matrix B: ");
     scanf("%d", &mb);
    } while (mb <= 0);

    int ** A = memory_allocation(na, na);
    int ** B = memory_allocation(nb, mb);
    int ** C = NULL;

    fill_matrix(A, na, na, "A");
    fill_matrix(B, nb, mb, "B");

    print_matrix(A, na, na, "A");
    print_matrix(B, nb, mb, "B");

    do {
        printf("\n================ MENU ================\n");
        printf("1. Find max and min elements of A below the main diagonal\n");
        printf("2. Transpose matrix B\n");
        printf("3. Find matrix product A x B\n");
        printf("4. Sort matrix A\n");
        printf("5. Sum of rows of A and columns of B\n");
        printf("6. Print current matrices A, B, and C\n");
        printf("0. Exit program\n");
        printf("======================================\n");
        printf("Choose an action: ");
        scanf("%d", &choice);

        switch (choice)
          {
            case 1:
              {
                int max_a, min_a;
                max_min(A, na, &max_a, &min_a);
                printf("Maximum element below main diagonal of A: %d\n", max_a);
                printf("Minimum element below main diagonal of A: %d\n", min_a);

                break;
              }

            case 2:
              {
                B = transpose_b(B, nb, mb);

                int temp = nb;
                nb = mb;
                mb = temp;
                print_matrix(B, nb, mb, "B (transposed)");
                printf("Dimension of B is now %dx%d.\n", nb, mb);

                break;
              }

            case 3:
               {
                if (na != nb)
                  {
                    printf("\nError: Matrices A (%dx%d) and B (%dx%d) are not compatible!\n", na, na, nb, mb);
                    printf("Number of columns of A (%d) does not equal number of rows of B (%d).\n", na, nb);
                    printf("Transpose B again to restore compatibility.\n");
                } else
                   {
                    if (C != NULL)
                     {
                        clearMemory(C, na);
                     }
                    C = mult_a_b(B, nb, mb, A, na);
                    if (C != NULL)
                       {
                        printf("\nMatrix product A x B computed successfully.\n");
                        print_matrix(C, na, mb, "C = A x B");
                       }
                }

                break;
            }

            case 4:
              {
                sort_matrix_A(A, na, na);
                print_matrix(A, na, na, "A (after sorting)");

                break;
              }

            case 5:
                {
                sum_rows_cols(A, na, B, nb, mb);

                break;
            }

            case 6:
              {
                print_matrix(A, na, na, "A (current)");
                print_matrix(B, nb, mb, "B (current)");
                if (C != NULL)
                  {
                    print_matrix(C, na, mb, "C (current)");
                  } else
                   {
                    printf("\nMatrix C has not been computed yet.\n");
                   }

                break;
            }
            case 0:
              {
                printf("Exiting program...\n");

                break;
              }

            default:
                printf("Invalid menu choice!\n");
        }
    } while (choice != 0);

    clearMemory(A, na);
    clearMemory(B, nb);
    if (C != NULL)
       {
        clearMemory(C, na);
       }

    return 0;
}

//------------------------------------------------------------------------------------

int ** memory_allocation(int rows, int cols)              // Функція виділення динамічної пам'яті для двовимірного масиву
 {
    int i = 0;
    int ** matrix = (int **)malloc(rows * sizeof(int *));
    if (!matrix)
       {
        printf("Memory allocation error!\n");
        exit(1);
       }
    for (i = 0; i < rows; i++)
       {
        matrix[i] = (int *)malloc(cols * sizeof(int));
        if (!matrix[i])
         {
            printf("Memory allocation error!\n");
            exit(1);
         }
       }
    return matrix;
}

//------------------------------------------------------------------------------------

void clearMemory(int ** matrix, int rows)                                             // Функція звільнення динамічної пам'яті
{
    int i;
    for (i = 0; i < rows; i++)
    {
     free(matrix[i]);
    }
    free(matrix);
}

//------------------------------------------------------------------------------------

void print_matrix(int ** matrix, int rows, int cols, const char * name)                // Функція виведення матриці на екран
 {
    int i, j;
    printf("\nMatrix %s (%dx%d):\n", name, rows, cols);
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            printf("%5d ", matrix[i][j]);
        }
        printf("\n");
    }
}

//------------------------------------------------------------------------------------

void fill_matrix(int ** matrix, int rows, int cols, const char * name)                 // Функція заповнення матриці за вибором користувача
{
    int choice, i, j;
    printf("\nChoose the method to fill matrix %s:\n", name);
    printf("1 - Input from keyboard\n");
    printf("2 - Random number generator \n");
    printf("3 - Formula \n");                                                          //(A[i][j] = (i + 1) * (j + 1) - i + j)
    printf("Your choice: ");
    scanf("%d", &choice);

    switch (choice)
     {
        case 1:
            printf("Enter elements of matrix %s:\n", name);
            for (i = 0; i < rows; i++)
            {
                for (j = 0; j < cols; j++)
                {
                 printf("%s[%d][%d] = ", name, i, j);
                 scanf("%d", &matrix[i][j]);
                }
            }
            break;

        case 2:
            for (i = 0; i < rows; i++)
            {
                for (j = 0; j < cols; j++)
                    {
                    matrix[i][j] = rand() % 101 - 50;                                  // від -50 до 50
                }
            }
            printf("Matrix %s filled with random numbers.\n", name);

            break;

        case 3:
            for (i = 0; i < rows; i++)
            {
                for (j = 0; j < cols; j++)
                {
                    matrix[i][j] = (i + 1) * (j + 1) - i + j;
                }
            }
            printf("Matrix %s filled using formula.\n", name);

            break;

        default:
            printf("Invalid choice! Filling with default formula.\n");
            for (i = 0; i < rows; i++)
            {
                for (j = 0; j < cols; j++)
                {
                    matrix[i][j] = i + j;
                }
            }
    }
}

//------------------------------------------------------------------------------------

void max_min(int ** A, int n_a, int * max_a, int * min_a)                              //Максимальний та мінімальний елемент матриці А нижче головної діагоналі (парний варіант)
 {
    int i, j;

    *max_a = A[1][0];
    *min_a = A[1][0];

    for (i = 1; i < n_a; i++)
    {
        for (j = 0; j < i; j++)
        {
            if (A[i][j] > *max_a) *max_a = A[i][j];
            if (A[i][j] < *min_a) *min_a = A[i][j];
        }
    }
}

//------------------------------------------------------------------------------------

int ** transpose_b(int ** B, int n_b, int m_b)                                         //Транспонування матриці B
 {
    int ** B_T = memory_allocation(m_b, n_b);
    int i, j;
    for (i = 0; i < n_b; i++)
    {
        for (j = 0; j < m_b; j++)
        {
            B_T[j][i] = B[i][j];
        }
    }
    clearMemory(B, n_b);
    return B_T;
}

//------------------------------------------------------------------------------------

int ** mult_a_b(int ** B, int n_b, int m_b, int ** A, int n_a)                         //Матричний добуток A*B
 {
    if (n_a != n_b)
    {
        printf("Matrices are not compatible for multiplication!\n");
        return NULL;
    }

    int ** C = memory_allocation(n_a, m_b);
    int i, j, k;

    for (i = 0; i < n_a; i++)
    {
        for (j = 0; j < m_b; j++)
        {
            C[i][j] = 0;
            for (k = 0; k < n_a; k++)
            {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    return C;
}

//------------------------------------------------------------------------------------

void bubble_sort(int * arr, int size)                                                  //Сортування за зростанням для масиву А
{
    int i, j, temp;
    for (i = 0; i < size - 1; i++)
    {
        for (j = 0; j < size - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

//------------------------------------------------------------------------------------

void sort_matrix_A(int ** A, int rows, int cols)                                       //Сортування елементів матриці А за зростанням
 {
    int mode, row_idx, i, j;
    printf("\nChoose sorting mode for matrix A:\n");
    printf("1 - Sort the entire matrix )\n");
    printf("2 - Sort elements within a chosen row only\n");
    printf("Your choice: ");
    scanf("%d", &mode);

    if (mode == 1)
    {
        int total = rows * cols;
        int * temp = (int *)malloc(total * sizeof(int));
        int idx = 0;
        for (i = 0; i < rows; i++)
        {
            for (j = 0; j < cols; j++)
            {
                temp[idx++] = A[i][j];
            }
        }

        bubble_sort(temp, total);
        idx = 0;
        for (i = 0; i < rows; i++)
        {
            for (j = 0; j < cols; j++)
            {
                A[i][j] = temp[idx++];
            }
        }
        free(temp);
        printf("The entire matrix A has been sorted in ascending order.\n");

    } else if (mode == 2)
     {
        printf("Enter row index to sort (from 0 to %d): ", rows - 1);
        scanf("%d", &row_idx);
        if (row_idx < 0 || row_idx >= rows)
        {
            printf("Invalid row index!\n");
            return;
        }
        bubble_sort(A[row_idx], cols);
        printf("Row %d of matrix A has been sorted in ascending order.\n", row_idx);
    } else
     {
        printf("Invalid choice!\n");
     }
}

//------------------------------------------------------------------------------------

void sum_rows_cols(int ** A, int n_a, int ** B, int n_b, int m_b)                      //Сума елементів рядків матриці А та стовпців матриці В
 {
    int i, j;

    printf("\nSums of elements of rows of matrix A:\n");
    for (i = 0; i < n_a; i++)
    {
        int sum = 0;
        for (j = 0; j < n_a; j++)
        {
            sum += A[i][j];
        }
        printf("Row %2d: sum = %d\n", i, sum);
    }

    printf("\nSums of elements of columns of matrix B:\n");
    for (j = 0; j < m_b; j++)
    {
        int sum = 0;
        for (i = 0; i < n_b; i++)
        {
            sum += B[i][j];
        }
        printf("Column %2d: sum = %d\n", j, sum);
    }
}
