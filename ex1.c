#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct student
{
    char firstname[50];
    char lastname[50];
    int age;
};

/************************************************************
 * Function: cmp_firstname
 * Description:
 *      Compares two students by first name.
 * Parameters:
 *      const void *a: Pointer to first element
 *      const void *b: Pointer to second element
 * Return:
 *      Negative, zero, or positive value
 ************************************************************/
int cmp_firstname(const void *a, const void *b)
{
    struct student *s1 = (struct student*)a;
    struct student *s2 = (struct student*)b;
    return strcmp(s1->firstname, s2->firstname);
}

/************************************************************
 * Function: cmp_lastname
 * Description:
 *      Compares two students by last name.
 * Parameters:
 *      const void *a: Pointer to first element
 *      const void *b: Pointer to second element
 * Return:
 *      Negative, zero, or positive value
 ************************************************************/
int cmp_lastname(const void *a, const void *b)
{
    struct student *s1 = (struct student*)a;
    struct student *s2 = (struct student*)b;
    return strcmp(s1->lastname, s2->lastname);
}

/************************************************************
 * Function: isolder
 * Description:
 *      Prints student if age > 20.
 * Parameters:
 *      void *p: Pointer to student
 * Return:
 *      None
 ************************************************************/
void isolder(void *p)
{
    struct student *s = (struct student*)p;
    if (s->age > 20)
        printf("%s %s %d\n", s->firstname, s->lastname, s->age);
}

/************************************************************
 * Function: apply
 * Description:
 *      Applies a function to each element in array.
 * Parameters:
 *      void *arr: Pointer to array
 *      int n: Number of elements
 *      int size: Size of each element
 *      void (*func)(void*): Function pointer
 * Return:
 *      None
 ************************************************************/
void apply(void *arr, int n, int size, void (*func)(void*))
{
    char *p = (char*)arr;
    for (int i = 0; i < n; i++)
        func(p + i * size);
}

int main()
{
    struct student arr[] = {
        {"John", "Smith", 22},
        {"Alice", "Brown", 19},
        {"David", "Clark", 25},
        {"Emma", "Davis", 18}
    };

    int n = sizeof(arr) / sizeof(arr[0]);

    qsort(arr, n, sizeof(struct student), cmp_firstname);
    printf("Sort by firstname:\n");
    for (int i = 0; i < n; i++)
        printf("%s %s %d\n", arr[i].firstname, arr[i].lastname, arr[i].age);

    qsort(arr, n, sizeof(struct student), cmp_lastname);
    printf("\nSort by lastname:\n");
    for (int i = 0; i < n; i++)
        printf("%s %s %d\n", arr[i].firstname, arr[i].lastname, arr[i].age);

    printf("\nAge > 20:\n");
    apply(arr, n, sizeof(struct student), isolder);

    return 0;
}