from typing import Optional


# Definition for singly-linked list (SLL)
class ListNode:
    def __init__(self, val=0, next=None):
        self.val = val
        self.next = next


class Solution:
    # REVERSE LINKED LIST (three-pointer approach) --> O(n) time and O(1) space
    def reverseList(self, head: Optional[ListNode]) -> Optional[ListNode]:
        prev = None
        curr = head

        while curr:
            nextNode = curr.next
            curr.next = prev
            prev = curr
            curr = nextNode

        return prev

    # REVERSE LINKED LIST (recursive) --> O(n) time and space
    def reverseListRecursive(self, head: Optional[ListNode]):
        if head == None or head.next == None:
            return head

        newHead = self.reverseListRecursive(head.next)
        head.next.next = head
        head.next = None

        return newHead


def main():
    # REVERSE LINKED LIST
    sol = Solution()
    head = ListNode(1)
    head.next = ListNode(2)
    head.next.next = ListNode(3)
    head.next.next.next = ListNode(4)
    head.next.next.next.next = ListNode(5)

    reversedList = sol.reverseList(head)
    reversedRecursiveList = sol.reverseListRecursive(reversedList)

    print("Reversed Linked List (Iterative):")
    curr = reversedList
    while curr:
        print(curr.val, end=" -> ")
        curr = curr.next
    print("None")

    print("Reversed Linked List (Recursive):")
    curr = reversedRecursiveList
    while curr:
        print(curr.val, end=" -> ")
        curr = curr.next
    print("None")


main()
