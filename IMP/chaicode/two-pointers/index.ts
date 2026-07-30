// TWO SUM 1 (Array is not sorted) (brute force) --> O(n^2) (#1)
function twoSum1(arr: number[], target: number): number[] {
  const n: number = arr.length;
  for (let i = 0; i <= n - 2; i++) {
    for (let j = i + 1; j <= n - 1; j++) {
      if (arr[i] + arr[j] === target) {
        return [i, j];
      }
    }
  }
  return [-1, -1];
}

// TWO SUM 1 (Array is not sorted) (optimal) --> O(n) (#1)
function twoSum1Optimal(arr: number[], target: number): number[] {
  const numMap = new Map<number, number>();

  for (let i = 0; i < arr.length; i++) {
    let complement: number = target - arr[i];

    if (numMap.has(complement)) {
      return [numMap.get(complement)!, i];
    }

    numMap.set(arr[i], i);
  }
  return [-1, -1];
}

// TWO SUM 2 (Array is sorted) (brute force) --> O(n^2)
function twoSum2(arr: number[], target: number): number[] {
  const n: number = arr.length;
  for (let i = 0; i <= n - 2; i++) {
    for (let j = i + 1; j <= n - 1; j++) {
      if (arr[i] + arr[j] === target) {
        return [i + 1, j + 1];
      }
    }
  }
  return [-1, -1];
}

// TWO SUM 2 (Array is sorted) (optimal) --> O(n)
function twoSum2Optimal(arr: number[], target: number): number[] {
  let low: number = 0;
  let high: number = arr.length - 1;

  while (low < high) {
    if (arr[low] + arr[high] === target) {
      return [low + 1, high + 1];
    } else if (arr[low] + arr[high] < target) {
      low++;
    } else {
      high--;
    }
  }

  return [-1, -1];
}

// VALID PALINDROME (string - removing all non-alphanumeric chars)
// BRUTE FORCE APPROACH? --> remove all non-alphanumeric chars, rev the string and check both the strings are identical or not --> O(n) both time and "SPACE"
// OPTIMAL APPROACH? --> Two pointers --> O(n) time and O(1) "SPACE"

// using 2 pointers --> still O(n) space
function isValidPalindrome0(str: string): boolean {
  let newS: string = "";

  for (const c of str) {
    if (/[a-zA-Z]/.test(c)) {
      newS += str.toLowerCase();
    } else if (/[0-9]/.test(c)) {
      newS += str;
    }
  }

  let left: number = 0;
  let right: number = str.length - 1;
  while (left < right) {
    if (newS[left] != newS[right]) {
      return false;
    }
    left++;
    right--;
  }
  return true;
}

// using 2 pointers --> O(1) space
function isValidPalindrome(str: string): boolean {
  let left: number = 0;
  let right: number = str.length - 1;

  while (left < right) {
    while (left < right && !/[a-zA-Z0-9]/.test(str[left])) {
      left++;
    }
    while (left < right && !/[a-zA-Z0-9]/.test(str[right])) {
      right--;
    }
    if (str[left].toLowerCase() != str[right].toLowerCase()) {
      return false;
    }
    left++;
    right--;
  }
  return true;
}

// 3SUM (brute force) --> O(n^3) time and O(n) space
function threeSum0(arr: number[]): number[][] {
  const uniqueTriplets = new Set<string>();
  const result: number[][] = [];
  const n: number = arr.length;

  for (let i = 0; i < n - 2; i++) {
    for (let j = i + 1; j < n - 1; j++) {
      for (let k = j + 1; k < n; k++) {
        if (arr[i] + arr[j] + arr[k] === 0) {
          const triplet: number[] = [arr[i], arr[j], arr[k]].sort(
            (a, b) => a - b,
          );

          const key: string = triplet.join(",");

          if (!uniqueTriplets.has(key)) {
            uniqueTriplets.add(key);
            result.push(triplet);
          }
        }
      }
    }
  }
  return result;
}

// 3SUM (optimal) --> O(n^2) time and O(1) space
function threeSum(arr: number[]): number[][] {
  arr.sort((a: number, b: number) => a - b);
  let result: number[][] = [];
  const n: number = arr.length;

  for (let i = 0; i < n - 2; i++) {
    if (i > 0 && arr[i] === arr[i + 1]) {
      continue;
    }
    let left: number = i + 1;
    let right: number = n - 1;

    while (left < right) {
      const total: number = arr[i] + arr[left] + arr[right];

      if (total === 0) {
        result.push([arr[i], arr[left], arr[right]]);
        left++;
        right--;

        while (left < right && arr[left] === arr[left - 1]) {
          left++;
        }
        while (left < right && arr[right] === arr[right + 1]) {
          right--;
        }
      } else if (total < 0) {
        left++;
      } else {
        right--;
      }
    }
  }
  return result;
}

function main() {
  // TWO SUM 1 (Array is not sorted)
  const twoSum1arr: number[] = [6, 4, 67, 34, 23, 12];
  const target1: number = 16;
  const twoSum1Index: number[] = twoSum1Optimal(twoSum1arr, target1);
  console.log(twoSum1Index);

  // TWO SUM 2 (Array is sorted)
  const twoSum2arr: number[] = [1, 2, 5, 7, 12, 17, 23];
  const target2: number = 40;
  const twoSum2Index: number[] = twoSum2Optimal(twoSum2arr, target2);
  console.log(twoSum2Index);

  // VALID PALINDROME
  const palindromeStr: string = "My name is Ravi, my roll no. is 5";
  const palindromeResult = isValidPalindrome(palindromeStr);
  console.log(palindromeResult);

  // 3SUM
  const threeSumArr: number[] = [-1, 0, 1, 2, -1, -4];
  const sum0Result: number[][] = threeSum(threeSumArr);
  console.log(sum0Result);
}

main();
