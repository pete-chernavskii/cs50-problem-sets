#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>

typedef struct array
{
    int *numbers;
    int size;
} array;

array files_into_arrays(const char *filename);
array copy_array(const array *source);
void Selection_sort(array *array);
void bubble_sort(array *array);
void Merge_sort(array *array);
void merge_sort_recursive(int *numbers, int *temp, int left, int right);
double calculate_time(void (*sort_function)(array *), array *data);
size_t calculate_memory(void (*sort_function)(array *), const array *data);
int is_sorted(const array *data);
int save_array(const array *data, const char *filename);
void free_array(array *data);
void print_time(const char *name, int size, double selection, double bubble, double merge);
void print_memory(const char *name, int size, size_t selection, size_t bubble, size_t merge);
void validate_and_save(array *small_selection, array *small_bubble, array *small_merge,array *medium_selection, array *medium_bubble, array *medium_merge,
    array *large_selection, array *large_bubble, array *large_merge);


int main(void)
{
    int status = 0;
    array small = {NULL, 0};
    array medium = {NULL, 0};
    array large = {NULL, 0};

    // copies for each sorting algorithm
    array small_selection = {NULL, 0};
    array small_bubble = {NULL, 0};
    array small_merge = {NULL, 0};

    array medium_selection = {NULL, 0};
    array medium_bubble = {NULL, 0};
    array medium_merge = {NULL, 0};

    array large_selection = {NULL, 0};
    array large_bubble = {NULL, 0};
    array large_merge = {NULL, 0};

    //load datasets
    small = files_into_arrays("random_small.txt");
    medium = files_into_arrays("random_medium.txt");
    large = files_into_arrays("random_large.txt");

    if (small.numbers == NULL ||  medium.numbers == NULL || large.numbers == NULL)
    {
    printf("Failed to load datasets\n");
    status = 1;
    goto cleanup;
    }

    small_selection = copy_array(&small);
    small_bubble = copy_array(&small);
    small_merge = copy_array(&small);

    medium_selection = copy_array(&medium);
    medium_bubble = copy_array(&medium);
    medium_merge = copy_array(&medium);

    large_selection = copy_array(&large);
    large_bubble = copy_array(&large);
    large_merge = copy_array(&large);

    // Check that all copies were created
    if (small_selection.numbers == NULL || small_bubble.numbers == NULL ||  small_merge.numbers == NULL ||  medium_selection.numbers == NULL || medium_bubble.numbers == NULL ||
        medium_merge.numbers == NULL || large_selection.numbers == NULL || large_bubble.numbers == NULL || large_merge.numbers == NULL)
    {
        printf("Failed to copy datasets\n");
        status = 1;
        goto cleanup;
    }

    // calculate time
    //S_S selection small, B_M bubble medium, M_L Merge large  etc...
    double S_S = calculate_time(Selection_sort, &small_selection);
    double B_S = calculate_time(bubble_sort, &small_bubble);
    double M_S = calculate_time(Merge_sort, &small_merge);

    double S_M = calculate_time(Selection_sort, &medium_selection);
    double B_M = calculate_time(bubble_sort, &medium_bubble);
    double M_M = calculate_time(Merge_sort, &medium_merge);

    double S_L = calculate_time(Selection_sort, &large_selection);
    double B_L = calculate_time(bubble_sort, &large_bubble);
    double M_L = calculate_time(Merge_sort, &large_merge);

    // calculate memory 
    // same logic here just added _M - memory
    size_t S_S_M = calculate_memory(Selection_sort, &small_selection);
    size_t B_S_M = calculate_memory(bubble_sort, &small_bubble);
    size_t M_S_M = calculate_memory(Merge_sort, &small_merge);

    size_t S_M_M = calculate_memory(Selection_sort, &medium_selection);
    size_t B_M_M = calculate_memory(bubble_sort, &medium_bubble);
    size_t M_M_M = calculate_memory(Merge_sort, &medium_merge);

    size_t S_L_M = calculate_memory(Selection_sort, &large_selection);
    size_t B_L_M = calculate_memory(bubble_sort, &large_bubble);
    size_t M_L_M = calculate_memory(Merge_sort, &large_merge);

    printf("\n========== SORTING BENCHMARK ==========\n");

    print_time("SMALL", small.size, S_S, B_S, M_S);
    print_time("MEDIUM", medium.size, S_M, B_M, M_M);
    print_time("LARGE", large.size, S_L, B_L, M_L);
    printf("\n========== AUXILIARY MEMORY ==========\n");

    print_memory("SMALL", small.size, S_S_M, B_S_M, M_S_M);
    print_memory("MEDIUM", medium.size, S_M_M, B_M_M, M_M_M);
    print_memory("LARGE", large.size, S_L_M, B_L_M, M_L_M);
    validate_and_save(&small_selection, &small_bubble, &small_merge, &medium_selection, &medium_bubble, &medium_merge, &large_selection, &large_bubble, &large_merge);

cleanup:
    free_array(&small);
    free_array(&medium);
    free_array(&large);

    free_array(&small_selection);
    free_array(&small_bubble);
    free_array(&small_merge);

    free_array(&medium_selection);
    free_array(&medium_bubble);
    free_array(&medium_merge);

    free_array(&large_selection);
    free_array(&large_bubble);
    free_array(&large_merge);

    return status;
}


array files_into_arrays(const char *filename)
{
    FILE *file = fopen(filename, "r");

    if (file == NULL)
    {
        printf("Error opening file: %s\n", filename);
        return (array){NULL, 0};
    }
    int num;
    int size = 0;

    while (fscanf(file, "%d", &num) == 1)
    {
        size++;
    }
    rewind(file);
    int *numbers = malloc(size * sizeof(int));

    if (numbers == NULL && size > 0)
    {
        fclose(file);
        return (array){NULL, 0};
    }
    for (int i = 0; i < size; i++)
    {
        if (fscanf(file, "%d", &numbers[i]) != 1)
        {
            free(numbers);
            fclose(file);
            return (array){NULL, 0};
        }
    }
    fclose(file);

    return (array){numbers, size};
}

array copy_array(const array *source)
{
    int *copy = malloc(source->size * sizeof(int));

    if (copy == NULL && source->size > 0)
    {
        return (array){NULL, 0};
    }

    memcpy(copy, source->numbers, source->size * sizeof(int));

    return (array){copy, source->size};
}

void Selection_sort(array *array)
{
    int tmp;
    for (int i = 0; i < array->size - 1; i++)
    {
       int min_ind = i;
       for (int j = i + 1; j <array->size; j++)
       {
        if(array->numbers[min_ind] > array->numbers[j])
        {
            min_ind = j;
        } 
       }
       tmp = array->numbers[i];
       array->numbers[i] = array->numbers[min_ind];
       array->numbers[min_ind] = tmp;
    }
}

void bubble_sort(array *array)
{
    for (int i = 0; i< array->size-1;i++)
    {
        for (int j = 0; j<array->size - i - 1;j++)
        {
            if (array->numbers[j] > array->numbers[j+1])
            {
                int tmp = array->numbers[j];
                array->numbers[j] = array->numbers[j+1];
                array->numbers[j+1] = tmp;
            } 
        }
    }   
}

void merge_sort_recursive(int *numbers, int *temp, int left, int right)
{
    if (left >= right)
    {
        return;
    }

    int mid = left + (right - left) / 2;
    merge_sort_recursive(numbers, temp, left, mid);
    merge_sort_recursive(numbers, temp, mid + 1, right);
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right)
    {
        if (numbers[i] <= numbers[j])
        {
            temp[k] = numbers[i];
            i++;
        }
        else
        {
            temp[k] = numbers[j];
            j++;
        }
        k++;
    }

    while (i <= mid)
    {
        temp[k] = numbers[i];
        i++;
        k++;
    }

    while (j <= right)
    {
        temp[k] = numbers[j];
        j++;
        k++;
    }

    for (int x = left; x <= right; x++)
    {
        numbers[x] = temp[x];
    }
}

void Merge_sort(array *array)
{
    if (array == NULL || array->numbers == NULL || array->size <= 1)
    {
        return;
    }
    int *temp = malloc(array->size * sizeof(int));

    if (temp == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }
    merge_sort_recursive(array->numbers, temp, 0, array->size - 1);
    free(temp);
}

double calculate_time(void (*sort_function)(array *), array *array)
{
    clock_t start = clock();
    sort_function(array);
    clock_t end = clock();
    return (double)(end - start) / CLOCKS_PER_SEC;
}

size_t calculate_memory(void (*sort_function)(array *), const array *array)
{
    if (sort_function == Merge_sort)
    {
        return array->size * sizeof(int);
    }

    return 0;
}

int is_sorted(const array *array)
{
    for (int i = 0; i < array->size - 1; i++)
    {
        if (array->numbers[i] > array->numbers[i + 1])
        {
            return 0;
        }
    }

    return 1;
}

int save_array(const array *array, const char *filename)
{
    FILE *file = fopen(filename, "w");

    if (file == NULL)
    {
        printf("Failed to create file: %s\n", filename);
        return 0;
    }

    for (int i = 0; i < array->size; i++)
    {
        fprintf(file, "%d\n", array->numbers[i]);
    }
    fclose(file);
    printf("Saved: %s\n", filename);
    return 1;
}

void free_array(array *array)
{
    free(array->numbers);
    array->numbers = NULL;
    array->size = 0;
}


void print_time(const char *name, int size, double selection, double bubble, double merge)
{
    printf("\n%s DATASET (%d numbers)\n", name, size);
    printf("Selection Sort: %.6f seconds\n", selection);
    printf("Bubble Sort:    %.6f seconds\n", bubble);
    printf("Merge Sort:     %.6f seconds\n", merge);
}


void print_memory(const char *name, int size, size_t selection, size_t bubble, size_t merge)
{
    printf("\n%s DATASET (%d numbers)\n", name, size);
    printf("Selection Sort: %zu bytes\n", selection);
    printf("Bubble Sort:    %zu bytes\n", bubble);
    printf("Merge Sort:     %zu bytes\n", merge);
}

void validate_and_save(array *small_selection, array *small_bubble, array *small_merge,array *medium_selection, array *medium_bubble, array *medium_merge, 
    array *large_selection, array *large_bubble, array *large_merge)
{
    printf("\n========== SORTING VALIDATION ==========\n");
    array *datasets[] = {
        small_selection, small_bubble, small_merge,
        medium_selection, medium_bubble, medium_merge,
        large_selection, large_bubble, large_merge
    };

    const char *names[] = {
        "Small - Selection", "Small - Bubble", "Small - Merge",
        "Medium - Selection", "Medium - Bubble", "Medium - Merge",
        "Large - Selection", "Large - Bubble", "Large - Merge"
    };

    const char *filenames[] = {
        "small_selection_sorted.txt",
        "small_bubble_sorted.txt",
        "small_merge_sorted.txt",
        "medium_selection_sorted.txt",
        "medium_bubble_sorted.txt",
        "medium_merge_sorted.txt", 
        "large_selection_sorted.txt",
        "large_bubble_sorted.txt",
        "large_merge_sorted.txt"
    };
    printf("\n========== VALIDATION RESULTS ==========\n");

    for (int i = 0; i < 9; i++)
    {
        int result = is_sorted(datasets[i]);

        printf("%-20s: %s\n", names[i], result ? "PASSED" : "FAILED");
    }

    printf("\n========== SAVING SORTED ARRAYS ==========\n");

    for (int i = 0; i < 9; i++)
    {
        if (is_sorted(datasets[i]))
        {
            save_array(datasets[i], filenames[i]);
        }
    }
}