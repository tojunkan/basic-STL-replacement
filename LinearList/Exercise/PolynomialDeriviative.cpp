#include <stdio.h>

int main() {
    // 最多 1001 项，开 1005 足够
    int c[1005], p[1005];
    int n = 0;   // 实际项数

    // 读到不能再读为止（EOF）
    while (scanf("%d%d", &c[n], &p[n]) == 2) {
        n++;
    }

    int first = 1;
    for (int i = 0; i < n; i++) {
        int coe = c[i];
        int po = p[i];

        if (po == 0) {
            // 常数项，导数为0，不输出
            continue;
        }

        int new_coe = coe * po;
        int new_po = po - 1;

        if (!first) printf(" ");
        printf("%d %d", new_coe, new_po);
        first = 0;
    }

    // 一项都没输出，输出 0 0
    if (first) {
        printf("0 0");
    }

    printf("\n");
    return 0;
}