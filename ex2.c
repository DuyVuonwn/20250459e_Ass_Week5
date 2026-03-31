#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 101

struct node
{
    char word[100];
    int count;
    struct node *next;
};

struct node *hashtab[TABLE_SIZE];

/************************************************************
 * Function: hash
 * Description:
 *      Computes hash value for a string.
 * Parameters:
 *      char *s: Input string
 * Return:
 *      Hash index
 ************************************************************/
unsigned hash(char *s)
{
    unsigned h = 0;
    while (*s)
        h = h * 31 + *s++;
    return h % TABLE_SIZE;
}

/************************************************************
 * Function: lookup
 * Description:
 *      Searches for a word in hash table. If not found,
 *      creates a new node.
 * Parameters:
 *      char *word: Word to search
 * Return:
 *      Pointer to node
 ************************************************************/
struct node* lookup(char *word)
{
    unsigned h = hash(word);
    struct node *p = hashtab[h];

    while (p)
    {
        if (strcmp(p->word, word) == 0)
            return p;
        p = p->next;
    }

    // not found → create new
    p = (struct node*)malloc(sizeof(struct node));
    strcpy(p->word, word);
    p->count = 0;
    p->next = hashtab[h];
    hashtab[h] = p;

    return p;
}

/************************************************************
 * Function: cleartable
 * Description:
 *      Frees all memory used by hash table.
 * Parameters:
 *      None
 * Return:
 *      None
 ************************************************************/
void cleartable(void)
{
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        struct node *p = hashtab[i];
        while (p)
        {
            struct node *tmp = p;
            p = p->next;
            free(tmp);
        }
        hashtab[i] = NULL;
    }
}

int main()
{
    char *words[] = {"apple", "banana", "apple", "orange", "banana", "apple"};
    int n = sizeof(words) / sizeof(words[0]);

    for (int i = 0; i < n; i++)
    {
        struct node *p = lookup(words[i]);
        p->count++;
    }

    for (int i = 0; i < TABLE_SIZE; i++)
    {
        struct node *p = hashtab[i];
        while (p)
        {
            printf("%s: %d\n", p->word, p->count);
            p = p->next;
        }
    }

    cleartable();
    return 0;
}