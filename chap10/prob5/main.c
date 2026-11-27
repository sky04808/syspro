#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

/* head, tail은 데이터가 없는 헤더(더미) 노드.
   head->next : 큐의 맨 앞(front) 노드 (꺼내는 쪽)
   tail->next : 큐의 맨 뒤(rear) 노드  (넣는 쪽)
   포인터를 값으로 넘겨도 head->next, tail->next를 바꾸면 main의 큐가 바뀐다. */

/* addq: 새 노드를 만들어 큐의 맨 뒤에 삽입 */
void addq(struct node *head, struct node *tail, int data)
{
    struct node *p = (struct node *) malloc(sizeof(struct node));
    if (p == NULL) {
        perror("malloc");
        exit(1);
    }
    p->data = data;
    p->next = NULL;

    if (head->next == NULL)       // 빈 큐: 새 노드가 맨 앞이자 맨 뒤
        head->next = p;
    else                          // 기존 맨 뒤 노드 뒤에 연결
        tail->next->next = p;
    tail->next = p;               // 새 노드가 맨 뒤가 됨
}

/* delete: 맨 앞 노드를 꺼내 값을 반환하고 메모리 해제 */
int delete(struct node *head, struct node *tail)
{
    struct node *p = head->next;
    int data;

    if (p == NULL) {              // 빈 큐
        fprintf(stderr, "Queue is empty\n");
        exit(2);
    }
    data = p->data;
    head->next = p->next;         // 맨 앞 노드를 리스트에서 분리
    if (head->next == NULL)       // 마지막 노드를 꺼냈으면 tail도 비움
        tail->next = NULL;
    free(p);
    return data;
}

int main()
{
    struct node head = {0, NULL};  // 헤더 노드 (front)
    struct node tail = {0, NULL};  // 헤더 노드 (rear)
    int n;

    /* 자연수(1 이상의 정수)가 입력되는 동안 addq */
    while (scanf("%d", &n) == 1 && n > 0)
        addq(&head, &tail, n);

    /* 자연수 외의 값이 입력되면 전체 큐 출력 (FIFO 순서) */
    printf("Print queue");
    while (head.next != NULL)
        printf("\n%d", delete(&head, &tail));

    return 0;
}
