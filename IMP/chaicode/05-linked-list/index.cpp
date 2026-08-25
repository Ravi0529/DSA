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

    // MERGE TWO SORTED LINKED LISTS (brute force) --> O((m + n) log(m + n)) time and O(m + n) space
    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
        vector<int> vals;

        while (list1 != nullptr) {
            vals.push_back(list1->val);
            list1 = list1->next;
        }

        while (list2 != nullptr) {
            vals.push_back(list2->val);
            list2 = list2->next;
        }

        sort(vals.begin(), vals.end());

        ListNode dummy(0);
        ListNode* tail = &dummy;

        for (int val : vals) {
            tail->next = new ListNode(val);
            tail = tail->next;
        }

        return dummy.next;
    }

    // MERGE TWO SORTED LINKED LISTS (two-pointer approach) --> O(m + n) time and O(1) space
    ListNode* mergeTwoListsTwoPointers(ListNode* list1, ListNode* list2) {
        ListNode dummy(0);
        ListNode* tail = &dummy;
        
        while (list1 != nullptr && list2 != nullptr) {
            if (list1->val <= list2->val) {
                tail->next = list1;
                list1 = list1->next;
            } else {
                tail->next = list2;
                list2 = list2->next;
            }
            tail = tail->next;
        }

        if (list1 != nullptr) {
            tail->next = list1;
        } else {
            tail->next = list2;
        }

        return dummy.next;
    }

    // ADD TWO NUMBERS (optimal) --> O(max(m, n)) time and space
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        ListNode dummy(0);
        ListNode* tail = &dummy;
        int carry = 0;

        while (l1 != nullptr || l2 != nullptr || carry != 0) {
            int sum = carry;

            if (l1 != nullptr) {
                sum += l1->val;
                l1 = l1->next;
            }

            if (l2 != nullptr) {
                sum += l2->val;
                l2 = l2->next;
            }

            carry = sum / 10;

            tail->next = new ListNode(sum % 10);
            tail = tail->next;
        }

        return dummy.next;
    }

    // LINKED LIST CYCLE DETECTION (Floyd's Tortoise and Hare) --> O(n) time and O(1) space
    bool hasCycle(ListNode* head) {
        if (head == nullptr || head->next == nullptr) {
            return false;
        }

        ListNode* slow = head;
        ListNode* fast = head;

        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;

            if (slow == fast) {
                return true;
            }
        }

        return false;
    }

    // PALINDROME LINKED LIST (optimal) --> O(n) time and O(1) space
    bool isPalindrom(ListNode* head) {
        if (head == nullptr || head->next == nullptr) {
            return true;
        }

        ListNode* slow = head;
        ListNode* fast = head;

        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
        }

        ListNode* prev = nullptr;
        ListNode* curr = slow;

        while (curr != nullptr) {
            ListNode* nextNode = curr->next;
            curr->next = prev;
            prev = curr;
            curr = nextNode;
        }

        ListNode* p1 = head;
        ListNode* p2 = prev;

        while (p2 != nullptr) {
            if (p1->val != p2->val) {
                return false;
            }
            p1 = p1->next;
            p2 = p2->next;
        }

        return true;
    }

    // REMOVE NTH NODE FROM END OF LIST (brute force) --> O(n)*2 time and O(1) space
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        int L = 0;
        ListNode* curr = head;

        while (curr != nullptr) {
            L++;
            curr = curr->next;
        }

        if (L == n) {
            ListNode* newHead = head->next;
            delete head;
            return newHead;
        }

        curr = head;
        for (int i = 1; i < L - n; i++) {
            curr = curr->next;
        }

        ListNode* nodeToDelete = curr->next;
        curr->next = curr->next->next;
        delete nodeToDelete;

        return head;
    }

    // REMOVE NTH NODE FROM END OF LIST (optimal) --> O(n) time and O(1) space
    ListNode* removeNthFromEndOptimal(ListNode* head, int n) {
        ListNode dummy(0);
        dummy.next = head;

        ListNode* slow = &dummy;
        ListNode* fast = &dummy;

        for (int i = 0; i <= n; i++) {
            fast = fast->next;
        }

        while (fast != nullptr) {
            slow = slow->next;
            fast = fast->next;
        }

        ListNode* nodeToDelete = slow->next;
        slow->next = slow->next->next;
        delete nodeToDelete;

        return dummy.next;
    }

    // REORDER LIST (optimal) --> O(n) time and O(1) space
    void reorderList(ListNode* head) {
        if(!head || !head->next) {
            return;
        }

        ListNode* slow = head;
        ListNode* fast = head->next;

        while(fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
        }

        ListNode* second = slow->next;
        slow->next = nullptr;

        ListNode* prev = nullptr;
        while(second != nullptr) {
            ListNode* nextNode = second->next;
            second->next = prev;
            prev = second;
            second = nextNode;
        }

        ListNode* first = head;
        second = prev;

        while(second != nullptr) {
            ListNode* temp1 = first->next;
            ListNode* temp2 = second->next;

            first->next = second;
            second->next = temp1;

            first = temp1;
            second = temp2;
        }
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

    // MERGE TWO SORTED LINKED LISTS
    ListNode* list1 = new ListNode(1);
    list1->next = new ListNode(2);
    list1->next->next = new ListNode(4);

    ListNode* list2 = new ListNode(1);
    list2->next = new ListNode(3);
    list2->next->next = new ListNode(4);

    ListNode* merged = sol.mergeTwoLists(list1, list2);
    ListNode* mergedTwoPointers = sol.mergeTwoListsTwoPointers(list1, list2);

    // ADD TWO NUMBERS
    ListNode* num1 = new ListNode(2);
    num1->next = new ListNode(4);
    num1->next->next = new ListNode(3);

    ListNode* num2 = new ListNode(5);
    num2->next = new ListNode(6);
    num2->next->next = new ListNode(4);

    ListNode* sum = sol.addTwoNumbers(num1, num2);
    cout << "Sum of Two Numbers: ";
    while (sum != nullptr) {
        cout << sum->val << " ";
        sum = sum->next;
    }
    cout << endl;

    // LINKED LIST CYCLE DETECTION
    ListNode* cycleList = new ListNode(3);
    cycleList->next = new ListNode(2);
    cycleList->next->next = new ListNode(0);
    cycleList->next->next->next = new ListNode(-4);
    cycleList->next->next->next->next = cycleList->next; // Create a cycle

    bool hasCycle = sol.hasCycle(cycleList);
    cout << "Linked List has cycle: " << (hasCycle ? "true" : "false") << endl;

    // PALINDROME LINKED LIST
    ListNode* palindromeList = new ListNode(1);
    palindromeList->next = new ListNode(2);
    palindromeList->next->next = new ListNode(2);
    palindromeList->next->next->next = new ListNode(1);
    
    bool isPalindrome = sol.isPalindrom(palindromeList);
    cout << "Linked List is palindrome: " << (isPalindrome ? "true" : "false") << endl;

    // REMOVE NTH NODE FROM END OF LIST
    ListNode* removeList = new ListNode(1);
    removeList->next = new ListNode(2);
    removeList->next->next = new ListNode(3);
    removeList->next->next->next = new ListNode(4);
    removeList->next->next->next->next = new ListNode(5);

    int n = 2;
    ListNode* updatedList = sol.removeNthFromEnd(removeList, n);
    cout << "Linked List after removing " << n << "th node from end:" << endl;
    while (updatedList != nullptr) {
        cout << updatedList->val << " ";
        updatedList = updatedList->next;
    }
    cout << endl;

    // REORDER LIST
    ListNode* reorderList = new ListNode(1);
    reorderList->next = new ListNode(2);
    reorderList->next->next = new ListNode(3);
    reorderList->next->next->next = new ListNode(4);
    sol.reorderList(reorderList);

    cout << "Reordered Linked List: ";
    while (reorderList != nullptr) {
        cout << reorderList->val << " ";
        reorderList = reorderList->next;
    }
    cout << endl;
}
