// Definition for singly-linked list
class ListNode {
  val: number;
  next: ListNode | null;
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
}

main();
