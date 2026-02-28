#include <stdio.h>
#include <stdlib.h>
#include <time.h>

//#### Constants #####
#define MAX 5
// ##### typedefs ####
typedef struct q{
    int number;
    struct q *next;
    struct q *prev;
} REGTYPE;

// ##### Function declarations #####
REGTYPE* random_list(void);
REGTYPE* add_first(REGTYPE* temp, int data);

// ============================================================
// TEST MAIN
// ============================================================
int main(int argc, char *argv[])
{
    int nr = 0;
    REGTYPE *act_post, *head = NULL;

    srand(42); // Fixed seed for reproducibility

    // --- Test random_list ---
    head = random_list();
    act_post = head;
    while (act_post != NULL) {
        printf("\n Post nr %d : %d", nr++, act_post->number);
        act_post = act_post->next;
    }
    printf("\n");

    // --- Test add_first with value 42 ---
    head = add_first(head, 42);
    printf("First after add_first: %d\n", head->number);

    // --- Free list, rebuild, test with 0 ---
    while ((act_post = head) != NULL) {
        head = act_post->next;
        free(act_post);
    }
    head = random_list();
    head = add_first(head, 0);
    printf("First after add_first: %d\n", head->number);

    // --- Free list, rebuild, test with 100 ---
    while ((act_post = head) != NULL) {
        head = act_post->next;
        free(act_post);
    }
    head = random_list();
    head = add_first(head, 100);
    printf("First after add_first: %d\n", head->number);

    // --- Free the allocated memory ---
    while ((act_post = head) != NULL) {
        head = act_post->next;
        free(act_post);
    }
    return 0;
}
