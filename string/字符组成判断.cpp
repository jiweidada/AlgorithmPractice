//
// Created by 15728 on 2026/8/19.
//

// **题目**：两个字符串 Src 和 Des，分别统计其中大小写字母的数量（区分大小写），
// 判断 Des 中的字母是否足以组成 Src（即每个字母的数量 Des ≥ Src），满足输出 True，否则 False。

#include <cctype>
#include <stdio.h>
#include <string.h>

int canCompose(const char* src, const char* des) {

    int ascii_src[128] = {0};
    int ascii_des[128] = {0};

    for (int i = 0; src[i] != '\0'; i++) {
        if (isalpha(src[i]) ) {
            ascii_src[src[i]]++;
        }
    }

    for (int i = 0; des[i] != '\0'; i++) {
        if (isalpha(des[i]) ) {
            ascii_des[des[i]]++;
        }
    }

    for (int i=0; i<128; i++) {
        if (ascii_src[i] > ascii_des[i]) {
            return 0;
        }
    }
    return 1;
}


int main() {
    char src[1000], des[1000];
    scanf("%s %s", src, des);
    int ans = canCompose(src, des);
    printf("%d", ans);

    return 0;
}