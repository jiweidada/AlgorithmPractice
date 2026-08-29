//
// Created by 15728 on 2026/8/19.
//

// **题目**：输入十六进制字符串（如 "F0A3"），转成二进制后，输出连续最长的 1 的个数。

#include <stdio.h>
#include <string.h>
#include <string>

int hexValue(const char ch) {
    if (ch >= '0' && ch <= '9')
        return ch - '0';
    if (ch >= 'a' && ch <= 'f')
        return ch - 'a' + 10;
    if (ch >= 'A' && ch <= 'F')
        return ch - 'A' + 10;
    return -1;
}

int longestRunOfOnes(const char s[]) {
    int cnt = 0,maxcnt = 0;
    for (int i = 0; s[i] != '\0'; i++) {
        int num = hexValue(s[i]);
        for (int j = 3; j >= 0; j--) {
            if ( (num>>j) & 0x1) {
                cnt++;
                if (cnt > maxcnt) {maxcnt = cnt;}
            }else {
                cnt = 0;
            }
        }
    }
    return maxcnt;
}


int main(){
    char des[1000];
    scanf("%s", des);
    printf("%d\n", longestRunOfOnes(des));
    return 0;
}