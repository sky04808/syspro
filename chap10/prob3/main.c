#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char str[32] = "Do you like Linux?";
    char *ptr, *p;

    /* 1. malloc(): 힙에서 32바이트(문자열보다 큰 공간)를 할당받아 시작 주소 반환 */
    ptr = (char *) malloc(32);
    if (ptr == NULL) {
        perror("malloc");
        exit(1);
    }

    /* 2. memcpy(dest, src, n): src에서 n바이트를 dest로 복사
          끝의 널 문자('\0')까지 복사해야 하므로 strlen(str) + 1 */
    memcpy(ptr, str, strlen(str) + 1);
    puts(ptr);                         // Do you like Linux?

    /* 3. memset(s, c, n): s부터 n바이트를 문자 c로 채움
          ptr+12 위치('L') 1바이트를 'l'로 변경 */
    memset(ptr + 12, 'l', 1);
    puts(ptr);                         // Do you like linux?

    /* 4. memchr(s, c, n): s부터 n바이트 안에서 문자 c가 처음 나오는 주소 반환
          (없으면 NULL) */
    p = (char *) memchr(ptr, 'l', 18);
    if (p != NULL)
        puts(p);                       // like linux?

    /* 5. memmove(dest, src, n): src에서 n바이트를 dest로 복사
          영역이 겹쳐도 안전하게 동작 (memcpy는 겹치면 결과 보장 X)
          str+7("like Linux") 10바이트를 str+12 위치로 옮김 */
    memmove(str + 12, str + 7, 10);
    puts(str);                         // Do you like like Linux

    free(ptr);                         // 할당받은 메모리 반환
    return 0;
}
