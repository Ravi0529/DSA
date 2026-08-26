// Definition for singly-linked list
class ListNode {
  val: number;
  next: ListNode | null;
  prev!: ListNode;
  constructor(val?: number, next?: ListNode | null) {
    this.val = val === undefined ? 0 : val;
    this.next = next === undefined ? null : next;
  }
}

// REVERSE LINKED LIST (three-pointer approach) --> O(n) time and O(1) space
function reverseList(head: ListNode | null): ListNode | null {
  let prev: ListNode | null = null;
  let curr: ListNode | null = head;
  let nextNode: ListNode | null = null;

  while (curr != null) {
    nextNode = curr.next;
    curr.next = prev;
    prev = curr;
    curr = nextNode;
  }

  return prev;
}

// REVERSE LINKED LIST (recursive) --> O(n) time and space
function reverseListRecursive(head: ListNode | null): ListNode | null {
  if (head === null || head.next === null) {
    return head;
  }

  const newHead: ListNode | null = reverseListRecursive(head.next);
  head.next.next = head;
  head.next = null;

  return newHead;
}

// MERGE TWO SORTED LINKED LISTS (brute force) --> O((m + n) log(m + n)) time and O(m + n) space
function mergeTwoLists(
  list1: ListNode | null,
  list2: ListNode | null,
): ListNode | null {
  const mergedList: number[] = [];

  while (list1 !== null) {
    mergedList.push(list1.val);
    list1 = list1.next;
  }

  while (list2 !== null) {
    mergedList.push(list2.val);
    list2 = list2.next;
  }

  mergedList.sort((a, b) => a - b);

  const dummy: ListNode = new ListNode(0);
  let current: ListNode = dummy;

  for (const val of mergedList) {
    current.next = new ListNode(val);
    current = current.next;
  }

  return dummy.next;
}
// MERGE TWO SORTED LINKED LISTS (brute force) --> O(m + n) time and O(1) space
function mergeTwoListsTwoPointers(
  list1: ListNode | null,
  list2: ListNode | null,
): ListNode | null {
  const dummy: ListNode = new ListNode(0);
  let current: ListNode = dummy;

  while (list1 !== null && list2 !== null) {
    if (list1.val < list2.val) {
      current.next = list1;
      list1 = list1.next;
    } else {
      current.next = list2;
      list2 = list2.next;
    }
    current = current.next;
  }

  if (list1 !== null) {
    current.next = list1;
  } else if (list2 !== null) {
    current.next = list2;
  }

  return dummy.next;
}

// ADD TWO NUMBERS (optimal) --> O(max(m, n)) time and space
function addTwoNumbers(
  l1: ListNode | null,
  l2: ListNode | null,
): ListNode | null {
  const dummyHead: ListNode = new ListNode(0);
  let curr: ListNode | null = dummyHead;
  let carry: number = 0;

  while (l1 || l2 || carry) {
    const val1: number = l1 ? l1.val : 0;
    const val2: number = l2 ? l2.val : 0;

    const total: number = val1 + val2 + carry;
    carry = Math.floor(total / 10);
    curr.next = new ListNode(total % 10);
    curr = curr.next;

    if (l1) {
      l1 = l1.next;
    }
    if (l2) {
      l2 = l2.next;
    }
  }

  return dummyHead.next;
}

// LINKED LIST CYCLE DETECTION (Floyd's Cycle Detection Algorithm) --> O(n) time and O(1) space
function hasCycle(head: ListNode | null): boolean {
  if (head === null) {
    return false;
  }

  let slow: ListNode | null = head;
  let fast: ListNode | null = head;

  while (fast !== null && fast.next !== null) {
    slow = slow!.next;
    fast = fast.next.next;

    if (slow === fast) {
      return true;
    }
  }

  return false;
}

// PALINDROME LINKED LIST (optimal) --> O(n) time and O(1) space
function isPalindrome(head: ListNode | null): boolean {
  if (head === null || head.next === null) {
    return true;
  }

  let slow: ListNode | null = head;
  let fast: ListNode | null = head;

  while (fast !== null && fast.next !== null) {
    slow = slow!.next;
    fast = fast.next.next;
  }

  let prev: ListNode | null = null;
  let curr: ListNode | null = slow;

  while (curr !== null) {
    const nextNode: ListNode | null = curr.next;
    curr.next = prev;
    prev = curr;
    curr = nextNode;
  }

  let p1: ListNode | null = head;
  let p2: ListNode | null = prev;

  while (p2 !== null) {
    if (p1!.val !== p2.val) {
      return false;
    }
    p1 = p1!.next;
    p2 = p2.next;
  }

  return true;
}

// REMOVE NTH NODE FROM END OF LIST (optimal) --> O(n) time and O(1) space
function removeNthFromEnd(head: ListNode | null, n: number): ListNode | null {
  const dummy: ListNode = new ListNode(0);
  dummy.next = head;
  let slow: ListNode | null = dummy;
  let fast: ListNode | null = dummy;

  for (let i = 0; i <= n; i++) {
    fast = fast!.next;
  }

  while (fast !== null) {
    slow = slow!.next;
    fast = fast.next;
  }

  slow!.next = slow!.next!.next;

  return dummy.next;
}

// REORDER LIST (optimal) --> O(n) time and O(1) space
function reorderList(head: ListNode | null): void {
  if (head === null || head.next === null) {
    return;
  }

  let slow: ListNode | null = head;
  let fast: ListNode | null = head;

  while (fast !== null && fast.next !== null) {
    slow = slow!.next;
    fast = fast.next.next;
  }

  let prev: ListNode | null = null;
  let curr: ListNode | null = slow;

  while (curr !== null) {
    const nextNode: ListNode | null = curr.next;
    curr.next = prev;
    prev = curr;
    curr = nextNode;
  }

  let first: ListNode | null = head;
  let second: ListNode | null = prev;

  while (second !== null) {
    const temp1: ListNode | null = first!.next;
    const temp2: ListNode | null = second.next;
    first!.next = second;
    second.next = temp1;
    first = temp1;
    second = temp2;
  }
}

// SWAP NODES IN PAIRS (optimal) --> O(n) time and O(1) space
function swapPairs(head: ListNode | null): ListNode | null {
  const dummy: ListNode = new ListNode(0);
  dummy.next = head;
  let prev: ListNode = dummy;

  while (prev.next && prev.next.next) {
    const first: ListNode = prev.next;
    const second: ListNode = prev.next.next;

    first.next = second.next;
    second.next = first;
    prev.next = second;

    prev = first;
  }

  return dummy.next;
}

// LRU CACHE --> O(1) time and O(capacity) space
class LRUCache {
  private capacity: number;
  private cache: Map<number, ListNode>;
  private head: ListNode;
  private tail: ListNode;

  constructor(capacity: number) {
    this.capacity = capacity;
    this.cache = new Map();
    this.head = new ListNode(0);
    this.tail = new ListNode(0);
    this.head.next = this.tail;
    this.tail.prev = this.head;
  }

  get(key: number): number {
    if (this.cache.has(key)) {
      const node: ListNode = this.cache.get(key)!;
      this.moveToFront(node);
      return node.val;
    }
    return -1;
  }

  put(key: number, value: number): void {
    if (this.cache.has(key)) {
      const node: ListNode = this.cache.get(key)!;
      node.val = value;
      this.moveToFront(node);
    } else {
      const newNode: ListNode = new ListNode(value);
      this.cache.set(key, newNode);
      this.addToFront(newNode);
      if (this.cache.size > this.capacity) {
        const lastNode: ListNode | null = this.removeFromBack();
        if (lastNode) {
          this.cache.delete(lastNode.val);
        }
      }
    }
  }

  private moveToFront(node: ListNode): void {
    this.removeFromList(node);
    this.addToFront(node);
  }

  private addToFront(node: ListNode): void {
    node.next = this.head.next;
    node.prev = this.head;
    this.head.next!.prev = node;
    this.head.next = node;
  }

  private removeFromList(node: ListNode): void {
    node.prev.next = node.next;
    node.next!.prev = node.prev;
  }

  private removeFromBack(): ListNode | null {
    if (this.tail.prev === this.head) {
      return null;
    }
    const lastNode: ListNode = this.tail.prev;
    this.removeFromList(lastNode);
    return lastNode;
  }
}

function main() {
  // REVERSE LINKED LIST
  const head: ListNode = new ListNode(1);
  head.next = new ListNode(2);
  head.next.next = new ListNode(3);
  head.next.next.next = new ListNode(4);
  head.next.next.next.next = new ListNode(5);

  const reversed: ListNode | null = reverseList(head);
  const reversedRecursive: ListNode | null = reverseListRecursive(reversed);

  console.log("Reversed Linked List (Iterative):");
  let curr: ListNode | null = reversed;
  while (curr !== null) {
    console.log(curr.val);
    curr = curr.next;
  }

  console.log("Reversed Linked List (Recursive):");
  curr = reversedRecursive;
  while (curr !== null) {
    console.log(curr.val);
    curr = curr.next;
  }

  // MERGE TWO SORTED LINKED LISTS
  const list1: ListNode = new ListNode(1);
  list1.next = new ListNode(2);
  list1.next.next = new ListNode(4);

  const list2: ListNode = new ListNode(1);
  list2.next = new ListNode(3);
  list2.next.next = new ListNode(4);

  const merged: ListNode | null = mergeTwoLists(list1, list2);
  const mergedTwoPointers: ListNode | null = mergeTwoListsTwoPointers(
    list1,
    list2,
  );

  console.log("Merged Linked List (Brute Force):");
  curr = merged;
  while (curr !== null) {
    console.log(curr.val);
    curr = curr.next;
  }

  console.log("Merged Linked List (Two Pointers):");
  curr = mergedTwoPointers;
  while (curr !== null) {
    console.log(curr.val);
    curr = curr.next;
  }

  // ADD TWO NUMBERS
  const l1: ListNode = new ListNode(2);
  l1.next = new ListNode(4);
  l1.next.next = new ListNode(3);

  const l2: ListNode = new ListNode(5);
  l2.next = new ListNode(6);
  l2.next.next = new ListNode(4);

  const sum: ListNode | null = addTwoNumbers(l1, l2);
  console.log("Sum of Two Numbers:");
  curr = sum;
  while (curr !== null) {
    console.log(curr.val);
    curr = curr.next;
  }

  // LINKED LIST CYCLE DETECTION
  const cycleList: ListNode = new ListNode(3);
  cycleList.next = new ListNode(2);
  cycleList.next.next = new ListNode(0);
  cycleList.next.next.next = new ListNode(-4);
  cycleList.next.next.next.next = cycleList.next; // Create a cycle

  const cycleDetected: boolean = hasCycle(cycleList);
  console.log("Linked List has cycle:", cycleDetected ? "true" : "false");

  // PALINDROME LINKED LIST
  const palindromeList: ListNode = new ListNode(1);
  palindromeList.next = new ListNode(2);
  palindromeList.next.next = new ListNode(2);
  palindromeList.next.next.next = new ListNode(1);

  const isPalin: boolean = isPalindrome(palindromeList);
  console.log("Linked List is palindrome:", isPalin ? "true" : "false");

  // REMOVE NTH NODE FROM END OF LIST
  const removeList: ListNode = new ListNode(1);
  removeList.next = new ListNode(2);
  removeList.next.next = new ListNode(3);
  removeList.next.next.next = new ListNode(4);
  removeList.next.next.next.next = new ListNode(5);

  const n: number = 2;
  const updatedList: ListNode | null = removeNthFromEnd(removeList, n);
  console.log(`Linked List after removing ${n}th node from end:`);
  curr = updatedList;
  while (curr !== null) {
    console.log(curr.val);
    curr = curr.next;
  }

  // REORDER LIST
  const reorderListHead: ListNode = new ListNode(1);
  reorderListHead.next = new ListNode(2);
  reorderListHead.next.next = new ListNode(3);
  reorderListHead.next.next.next = new ListNode(4);
  reorderListHead.next.next.next.next = new ListNode(5);

  reorderList(reorderListHead);
  console.log("Reordered Linked List:");
  curr = reorderListHead;
  while (curr !== null) {
    console.log(curr.val);
    curr = curr.next;
  }

  // SWAP NODES IN PAIRS
  const swapList: ListNode = new ListNode(1);
  swapList.next = new ListNode(2);
  swapList.next.next = new ListNode(3);
  swapList.next.next.next = new ListNode(4);

  const swappedList: ListNode | null = swapPairs(swapList);
  console.log("Swapped Linked List in Pairs:");
  curr = swappedList;
  while (curr !== null) {
    console.log(curr.val);
    curr = curr.next;
  }

  // LRU CACHE
  const lruCache: LRUCache = new LRUCache(2);
  lruCache.put(1, 1);
  lruCache.put(2, 2);
  console.log("LRU Cache Get(1):", lruCache.get(1)); // returns 1
  lruCache.put(3, 3); // evicts key 2
  console.log("LRU Cache Get(2):", lruCache.get(2)); // returns -1 (not found)
  lruCache.put(4, 4); // evicts key 1
  console.log("LRU Cache Get(1):", lruCache.get(1)); // returns -1 (not found)
  console.log("LRU Cache Get(3):", lruCache.get(3)); // returns 3
  console.log("LRU Cache Get(4):", lruCache.get(4)); // returns 4
}

main();
