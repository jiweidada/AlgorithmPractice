// 示例：反转单链表。
// 结构模板：每个算法文件自带 main()，可独立编译运行。
// 新建算法时复制本文件结构，替换算法函数和 main 里的测试代码即可。
#include <iostream>

struct ListNode {
    int val;
    ListNode* next;
    explicit ListNode(int v) : val(v), next(nullptr) {}
};

// 迭代版反转链表
ListNode* reverseList(ListNode* head) {
    ListNode* prev = nullptr;
    ListNode* cur = head;
    while (cur != nullptr) {
        ListNode* next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    return prev;
}

int main() {
    // 构造链表 1 -> 2 -> 3
    ListNode* head = new ListNode(1);
    head->next = new ListNode(2);
    head->next->next = new ListNode(3);

    ListNode* rev = reverseList(head);
    for (ListNode* p = rev; p != nullptr; p = p->next) {
        std::cout << p->val << " ";
    }
    std::cout << std::endl;  // 期望输出：3 2 1
    return 0;
}
