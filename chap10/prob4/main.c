#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

/* top은 데이터가 없는 헤더(더미) 노드.
   실제 스택의 맨 위 노드는 top->next 이다.
   포인터를 값으로 넘겨도 top->next를 바꾸면 main의 스택이 바뀐다. */

/* push: 새 노드를 만들어 스택 맨 위(top 바로 뒤)에 삽입 */
void push(struct node *top, int data)
{
    struct node *p = (struct node *) malloc(sizeof(struct node));
    if (p == NULL) {
        perror("malloc");
        exit(1);
    }
    p->data = data;
    p->next = top->next;   // 새 노드가 기존 맨 위 노드를 가리킴
    top->next = p;         // 새 노드가 맨 위가 됨
}

/* pop: 맨 위 노드를 꺼내 값을 반환하고 메모리 해제 */
int pop(struct node *top)
{
    struct node *p = top->next;
    int data;

    if (p == NULL) {       // 빈 스택
        fprintf(stderr, "Stack is empty\n");
        exit(2);
    }
    data = p->data;
    top->next = p->next;   // 맨 위 노드를 리스트에서 분리
    free(p);
    return data;
}

int main()
{
    struct node top = {0, NULL};   // 헤더 노드 (빈 스택)
    int n;

    /* 자연수(1 이상의 정수)가 입력되는 동안 push */
    while (scanf("%d", &n) == 1 && n > 0)
        push(&top, n);

    /* 자연수 외의 값이 입력되면 전체 스택 출력 (LIFO 순서) */
    printf("Print stack");
    while (top.next != NULL)
        printf("\n%d", pop(&top));

    return 0;
}
