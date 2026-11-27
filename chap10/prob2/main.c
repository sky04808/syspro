#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 1. 학생 정보를 저장하기 위한 구조체 */
struct student {
    int id;
    char name[20];
    struct student *next;
};

/* 학생 정보를 입력받아 연결 리스트에 저장하고 학생 정보를 역순으로
   출력한다. */
int main()
{
    int count = 0, id;
    char name[20];
    struct student *p, *head = NULL;

    printf("학번과 이름을 입력하세요\n");

    /* 2. 학번에 정수 외의 값이 들어오면 scanf가 2를 반환하지 못해 반복 종료 */
    while (scanf("%d %19s", &id, name) == 2) {
        p = (struct student *) malloc(sizeof(struct student));
        if (p == NULL) {
            perror("malloc");
            exit(1);
        }
        p->id = id;
        strcpy(p->name, name);
        p->next = head;   // 새 노드를 리스트 맨 앞에 삽입
        head = p;
    }

    /* 3. 맨 앞에 삽입했으므로 head부터 따라가면 입력의 역순 */
    printf("\n* 학생 정보(역순) *\n");
    p = head;
    while (p != NULL) {
        count++;
        printf("학번: %d 이름: %s \n", p->id, p->name);
        p = p->next;
    }
    printf("총 %d 명입니다.\n", count);

    /* 할당받은 노드 모두 반환 */
    while (head != NULL) {
        p = head;
        head = head->next;
        free(p);
    }
    exit(0);
}
