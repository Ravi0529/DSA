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

    # MERGE TWO SORTED LINKED LISTS (brute force) --> O((m + n) log(m + n)) time and O(m + n) space
    def mergeTwoLists(
        self, list1: Optional[ListNode], list2: Optional[ListNode]
    ) -> Optional[ListNode]:
        mergedList = []
        while list1 and list2:
            if list1.val < list2.val:
                mergedList.append(list1.val)
                list1 = list1.next
            else:
                mergedList.append(list2.val)
                list2 = list2.next

        while list1:
            mergedList.append(list1.val)
            list1 = list1.next

        while list2:
            mergedList.append(list2.val)
            list2 = list2.next

        dummyHead = ListNode(0)
        curr = dummyHead
        for val in mergedList:
            curr.next = ListNode(val)
            curr = curr.next

        return dummyHead.next

    # MERGE TWO SORTED LINKED LISTS (brute force) --> O(m + n) time and O(1) space
    def mergeTwoListsTwoPointers(
        self, list1: Optional[ListNode], list2: Optional[ListNode]
    ) -> Optional[ListNode]:
        dummyHead = ListNode(0)
        curr = dummyHead

        while list1 and list2:
            if list1.val < list2.val:
                curr.next = list1
                list1 = list1.next
            else:
                curr.next = list2
                list2 = list2.next
            curr = curr.next

        if list1:
            curr.next = list1
        elif list2:
            curr.next = list2

        return dummyHead.next

    # ADD TWO NUMBERS (optimal) --> O(max(m, n)) time and space
    def addTwoNumbers(
        self, l1: Optional[ListNode], l2: Optional[ListNode]
    ) -> Optional[ListNode]:
        dummyHead = ListNode(0)
        curr = dummyHead
        carry = 0

        while l1 or l2 or carry:
            val1 = l1.val if l1 else 0
            val2 = l2.val if l2 else 0

            total = val1 + val2 + carry
            carry = total // 10
            curr.next = ListNode(total % 10)
            curr = curr.next

            if l1:
                l1 = l1.next
            if l2:
                l2 = l2.next

        return dummyHead.next

    # LINKED LIST CYCLE DETECTION (Floyd's Tortoise and Hare) --> O(n) time and O(1) space
    def hasCycle(self, head: Optional[ListNode]) -> bool:
        if not head or not head.next:
            return False

        slow = head
        fast = head.next

        while slow != fast:
            if not fast or not fast.next:
                return False
            slow = slow.next
            fast = fast.next.next

        return True

    # PALINDROME LINKED LIST (optimal) --> O(n) time and O(1) space
    def isPalindrom(self, head: Optional[ListNode]) -> bool:
        if not head or not head.next:
            return True

        slow = head
        fast = head
        while fast and fast.next:
            slow = slow.next
            fast = fast.next.next

        prev = None
        curr = slow
        while curr:
            nextNode = curr.next
            curr.next = prev
            prev = curr
            curr = nextNode

        p1 = head
        p2 = prev
        while p2:
            if p1.val != p2.val:
                return False
            p1 = p1.next
            p2 = p2.next

        return True

    # REMOVE NTH NODE FROM END OF LIST (optimal) --> O(n) time and O(1) space
    def removeNthFromEnd(self, head: Optional[ListNode], n: int) -> Optional[ListNode]:
        dummy = ListNode(0)
        dummy.next = head
        slow = dummy
        fast = dummy

        for _ in range(n + 1):
            fast = fast.next

        while fast:
            slow = slow.next
            fast = fast.next

        slow.next = slow.next.next

        return dummy.next

    # REORDER LIST (optimal) --> O(n) time and O(1) space
    def reorderList(self, head: Optional[ListNode]) -> None:
        if not head or not head.next:
            return

        slow = head
        fast = head
        while fast and fast.next:
            slow = slow.next
            fast = fast.next.next

        prev = None
        curr = slow
        while curr:
            nextNode = curr.next
            curr.next = prev
            prev = curr
            curr = nextNode

        first = head
        second = prev
        while second.next:
            temp1 = first.next
            temp2 = second.next

            first.next = second
            second.next = temp1

            first = temp1
            second = temp2

    # SWAP NODES IN PAIRS (optimal) --> O(n) time and O(1) space
    def swapPairs(self, head: Optional[ListNode]) -> Optional[ListNode]:
        dummy = ListNode(0)
        dummy.next = head
        prev = dummy

        while prev.next and prev.next.next:
            first = prev.next
            second = prev.next.next

            first.next = second.next
            second.next = first
            prev.next = second

            prev = first

        return dummy.next


# LRU CACHE --> O(1) time and O(capacity) space
class LRUCache:
    def __init__(self, capacity: int):
        self.capacity = capacity
        self.cache = {}
        self.order = []

    def LRUCache(self, capacity: int):
        self.capacity = capacity
        self.cache = {}
        self.order = []

    def get(self, key: int) -> int:
        if key in self.cache:
            self.order.remove(key)
            self.order.append(key)
            return self.cache[key]
        return -1

    def put(self, key: int, value: int) -> None:
        if key in self.cache:
            self.order.remove(key)
        elif len(self.cache) >= self.capacity:
            oldest_key = self.order.pop(0)
            del self.cache[oldest_key]

        self.cache[key] = value
        self.order.append(key)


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

    # MERGE TWO SORTED LINKED LISTS
    list1 = ListNode(1)
    list1.next = ListNode(2)
    list1.next.next = ListNode(4)

    list2 = ListNode(1)
    list2.next = ListNode(3)
    list2.next.next = ListNode(4)

    mergedList = sol.mergeTwoLists(list1, list2)
    mergedTwoPointers = sol.mergeTwoListsTwoPointers(list1, list2)

    print("Merged Linked List (Brute Force):")
    curr = mergedList
    while curr:
        print(curr.val, end=" -> ")
        curr = curr.next
    print("None")

    print("Merged Linked List (Two Pointers):")
    curr = mergedTwoPointers
    while curr:
        print(curr.val, end=" -> ")
        curr = curr.next
    print("None")

    # ADD TWO NUMBERS
    l1 = ListNode(2)
    l1.next = ListNode(4)
    l1.next.next = ListNode(3)

    l2 = ListNode(5)
    l2.next = ListNode(6)
    l2.next.next = ListNode(4)

    sumList = sol.addTwoNumbers(l1, l2)
    print("Sum of Two Numbers:")
    curr = sumList
    while curr:
        print(curr.val, end=" -> ")
        curr = curr.next
    print("None")

    # LINKED LIST CYCLE DETECTION
    cycleList = ListNode(3)
    cycleList.next = ListNode(2)
    cycleList.next.next = ListNode(0)
    cycleList.next.next.next = ListNode(-4)
    cycleList.next.next.next.next = cycleList.next  # Create a cycle

    hasCycle = sol.hasCycle(cycleList)
    print("Linked List has cycle:", "true" if hasCycle else "false")

    # PALINDROME LINKED LIST
    palindromeList = ListNode(1)
    palindromeList.next = ListNode(2)
    palindromeList.next.next = ListNode(2)
    palindromeList.next.next.next = ListNode(1)

    isPalindrome = sol.isPalindrom(palindromeList)
    print("Linked List is palindrome:", "true" if isPalindrome else "false")

    # REMOVE NTH NODE FROM END OF LIST
    removeList = ListNode(1)
    removeList.next = ListNode(2)
    removeList.next.next = ListNode(3)
    removeList.next.next.next = ListNode(4)
    removeList.next.next.next.next = ListNode(5)

    removedList = sol.removeNthFromEnd(removeList, 2)
    print("Linked List after removing nth node from end:")
    curr = removedList
    while curr:
        print(curr.val, end=" -> ")
        curr = curr.next
    print("None")

    # REORDER LIST
    reorderList = ListNode(1)
    reorderList.next = ListNode(2)
    reorderList.next.next = ListNode(3)
    reorderList.next.next.next = ListNode(4)
    reorderList.next.next.next.next = ListNode(5)

    sol.reorderList(reorderList)
    print("Reordered Linked List:")
    curr = reorderList
    while curr:
        print(curr.val, end=" -> ")
        curr = curr.next
    print("None")

    # SWAP NODES IN PAIRS
    swapList = ListNode(1)
    swapList.next = ListNode(2)
    swapList.next.next = ListNode(3)
    swapList.next.next.next = ListNode(4)

    swappedList = sol.swapPairs(swapList)
    print("Swapped Linked List in Pairs:")
    curr = swappedList
    while curr:
        print(curr.val, end=" -> ")
        curr = curr.next
    print("None")

    # LRU CACHE
    lruCache = LRUCache(2)
    lruCache.put(1, 1)
    lruCache.put(2, 2)
    print("LRU Cache Get(1):", lruCache.get(1))  # returns 1
    lruCache.put(3, 3)  # evicts key 2
    print("LRU Cache Get(2):", lruCache.get(2))  # returns -1 (not found)
    lruCache.put(4, 4)  # evicts key 1
    print("LRU Cache Get(1):", lruCache.get(1))  # returns -1 (not found)
    print("LRU Cache Get(3):", lruCache.get(3))  # returns 3
    print("LRU Cache Get(4):", lruCache.get(4))  # returns 4


main()
