//
// Created by 15728 on 2026/8/20.
//

// **题目**：输入一串字符，统计英文字母、空格、数字和其他字符的个数。

#include <stdio.h>
#include <string.h>
#include <ctype.h>



int main() {

    char src[1000] = "asdsdsdasdas 2131234 ""  *&^%$$";
    // scanf("%s",src);
    int letters = 0, spaces = 0, digits = 0, others = 0;
    for (int i=0; i<strlen(src); i++) {
        if (isalpha(src[i])) letters++;
        else if (src[i] == ' ') spaces++;
        else if (src[i] > '0' && src[i] < '9') digits++;
        else others++;
    }

    printf("%d %d %d %d ",letters,spaces,digits,others);

}
