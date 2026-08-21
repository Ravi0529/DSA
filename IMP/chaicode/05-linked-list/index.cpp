#include <iostream>
#include <vector>
#include <unordered_map>
#include <set>
#include <algorithm>
#include <unordered_set>
#include <string>
#include <deque>
#include <climits>
#include <stack>
using namespace std;

// Definition for singly-linked list (SLL)
struct ListNode {
    int val;
    ListNode* next;
    ListNode(): val(0), next(nullptr) {}
    ListNode(int x): val(x), next(nullptr) {}
    ListNode(int x, ListNode* next): val(x), next(next) {}
};

class Solution {
    // REVERSE LINKED LIST (three-pointer approach) --> O(n) time and O(1) space
public:
    ListNode* reverseList(ListNode* head) {
        ListNode* prev = nullptr;
        ListNode* curr = head;
        ListNode* nextNode = nullptr;

        while (curr != nullptr) {
            nextNode = curr->next;
            curr->next = prev;
            prev = curr;
            curr = nextNode;
        }

        return prev;
    }

    // REVERSE LINKED LIST (recursive) --> O(n) time and space
    ListNode* reverseListRecursive(ListNode* head) {
        if (head == nullptr || head->next == nullptr) {
            return head;
        }

        ListNode* newHead = reverseListRecursive(head->next);
        head->next->next = head;
        head->next = nullptr;

        return newHead;
    }
};

int main() {
    // REVERSE LINKED LIST
    Solution sol;
    ListNode* head = new ListNode(1);
    head->next = new ListNode(2);
    head->next->next = new ListNode(3);
    head->next->next->next = new ListNode(4);
    head->next->next->next->next = new ListNode(5);

    ListNode* reversed = sol.reverseList(head);
    ListNode* reversedRecursive = sol.reverseListRecursive(reversed);

    cout << "Reversed Linked List (Iterative): ";
    while (reversed != nullptr) {
        cout << reversed->val << " ";
        reversed = reversed->next;
    }
    cout << endl;

    cout << "Reversed Linked List (Recursive): ";
    while (reversedRecursive != nullptr) {
        cout << reversedRecursive->val << " ";
        reversedRecursive = reversedRecursive->next;
    }
    cout << endl;
}
