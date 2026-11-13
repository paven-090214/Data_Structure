#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define INF 1000
#define MAX_VERTICES 7

typedef struct {
    int vertex;
    int distance;
} NODE;

typedef struct {
    int n;
    int weight[MAX_VERTICES][MAX_VERTICES];
} GraphType;

int select_node(int start, GraphType* g, NODE* priority_queue, int* size);
void push_queue(NODE node, int* size, NODE* priority_queue);
NODE pop_queue(NODE* priority_queue, int* size);
void fine_vertex(GraphType* g, NODE* current, NODE* priority_queue, int* size, int* distance);

int main(void) {

    GraphType g = {
    7,
        {
            { 0,   7,   INF, INF, 3,   10,  INF },
            { 7,   0,   4,   INF, 2,   6,   INF },
            { INF, 4,   0,   2,   INF, INF, INF },
            { INF, 10,  2,   0,   11,  9,   4 },
            { 3,   2,   INF, 11,  0,   INF, 5 },
            { 10,  6,   INF, 9,   INF, 0,   INF },
            { INF, INF, INF, 4,   5,   INF, 0 }
        }
    };

    int start = 0;
    int distance[] = { INF, INF, INF, INF, INF, INF, INF };
    NODE priority_queue[100];

    int size = 0;
    start = select_node(start, &g, priority_queue, &size);
    if (start == -1)
        return 1;
    distance[start] = 0;

    NODE current = { start, 0 };

    fine_vertex(&g, &current, &priority_queue, &size, distance);
    for (int i = 0; i < g.n; i++) {
        printf("%d\t", i);
    }
    printf("\n");
    for (int i = 0; i < g.n; i++) {
        printf("%d\t", distance[i]);
    }
    return 0;
}

void fine_vertex(GraphType* g, NODE* current, NODE* priority_queue, int* size, int* distance) {

    while(*size > 0) {
        NODE pop;
        pop = pop_queue(priority_queue, size);
        current->distance = pop.distance;
        current->vertex = pop.vertex;
        for (int j = 0; j < g->n; j++) {
            if (g->weight[current->vertex][j] != INF) {
                NODE node;
                node.vertex = j;
                node.distance = current->distance + g->weight[current->vertex][j];
                if (distance[j] > node.distance) {
                    push_queue(node, size, priority_queue);
                    distance[j] = node.distance;
                }
            }
        }
        printf("-> current node : %d\n", current->vertex);
    }
}

int select_node(int start, GraphType* g, NODE* priority_queue, int* size) {
    printf("start vertex : ");
    scanf("%d", &start);

    if (g->n <= start || start <= -1) {
        printf("Enter a value between 0 and %d.\n", g->n - 1);
        return -1;
    }
    NODE node;
    node.vertex = start;
    node.distance = 0;

    push_queue(node, size, priority_queue);

    return start;
}

void push_queue(NODE node, int *size, NODE* priority_queue) {
    int index = (*size) + 1;

    if ((*size) == 0) {
        priority_queue[index] = node;
    }
    else {
        priority_queue[index] = node;
        while (index != 1 && index != 0) {
            if (priority_queue[index / 2].distance > priority_queue[index].distance) {
                NODE temp = priority_queue[index / 2];
                priority_queue[index / 2] = priority_queue[index];
                priority_queue[index] = temp;
            }
            index /= 2;
        }
    }
    (*size)++;
}

NODE pop_queue(NODE* priority_queue, int* size) {
    int index = 1;
    NODE node;
    node.distance = priority_queue[index].distance;
    node.vertex = priority_queue[index].vertex;
    printf("pop_node\nvertex : %d, distance : %d\n", node.vertex, node.distance);

    if ((*size) == 1) {
        (*size)--;
        return priority_queue[index];
    }

    priority_queue[index] = priority_queue[(*size)];
    (*size)--;

    while (index * 2 <= (*size)) {
        NODE parents = priority_queue[index];

        if ((index * 2 + 1) <= (*size)) {
            if (priority_queue[index].distance > priority_queue[index * 2].distance ||
                priority_queue[index].distance > priority_queue[index * 2 + 1].distance) {

                if (priority_queue[index * 2].distance <= priority_queue[index * 2 + 1].distance) {
                    priority_queue[index] = priority_queue[index * 2];
                    priority_queue[index * 2] = parents;
                    index *= 2;
                }

                else {
                    priority_queue[index] = priority_queue[index * 2 + 1];
                    priority_queue[index * 2 + 1] = parents;
                    index = index * 2 + 1;
                }
            }
            else
                break;
        }
        else {
            if (priority_queue[index].distance > priority_queue[index * 2].distance) {
                priority_queue[index] = priority_queue[index * 2];
                priority_queue[index * 2] = parents;
            }
            break;
        }
    }
    return node;
}