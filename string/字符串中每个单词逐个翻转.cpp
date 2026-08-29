//
// Created by 15728 on 2026/8/20.
//

// **题目**：给定字符串，将其中每个单词的**字母顺序**逐个翻转，标点符号不翻转。函数签名：`char* ReverseString(char* Source)`。
// 示例：输入 `"I Am a Programmer!"` → 输出 `"I mA a remmargorP!"`（"Programmer!" 只翻转字母部分，感叹号不动）。

#include <stdio.h>
#include <string.h>
#include <ctype.h>

int isChar(const char s) {
    if (s >= 'a' && s <= 'z') {
        return 1;
    }
    else if (s >= 'A' && s <= 'Z') {
        return 1;
    }
    return 0;
}

void reverse(char s[],int left,int right) {
    while (left < right) {
        char temp = s[left];
        s[left] = s[right];
        s[right] = temp;
        left++;
        right--;
    }

}

char* ReverseString(char* Source) {

    int i = 0;
    while (Source[i]) {
       if ( isChar(Source[i]) ) {
           int j = i;
           while ( Source[j] &&isChar(Source[j])){
               j++;
           }
           reverse(Source,i,j-1);
           i = j;

       }else {
            i++;
       }
    }

    return Source;
}

int main() {
    char str[100] = "I Am a Programmer!";
    printf("%s\n", ReverseString(str));   // 打印修改后的字符串
    return 0;
}