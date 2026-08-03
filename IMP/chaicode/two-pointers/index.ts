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

function maxArea0(arr: number[]): number {
  let max: number = 0;
  const n: number = arr.length;

  for (let i = 0; i < n - 1; i++) {
    for (let j = i + 1; j < n; j++) {
      let area: number = (j - i) * Math.min(arr[i], arr[j]);

      if (area > max) {
        max = area;
      }
    }
  }

  return max;
}

function maxArea(arr: number[]): number {
  let maxNo: number = 0;
  let left: number = 0;
  let right: number = arr.length - 1;

  while (left < right) {
    let area: number = (right - left) * Math.min(arr[left], arr[right]);
    maxNo = Math.max(area, maxNo);

    if (arr[left] <= arr[right]) {
      left++;
    } else {
      right--;
    }
  }

  return maxNo;
}

// VALID TRIANGLE NUMBER (brute force) --> O(n^3)
function triangleNumber0(arr: number[]): number {
  let count: number = 0;
  const n: number = arr.length;

  for (let i = 0; i < n - 2; i++) {
    for (let j = i + 1; j < n - 1; j++) {
      for (let k = j + 1; k < n; k++) {
        if (arr[i] + arr[j] < arr[k]) {
          count++;
        }
      }
    }
  }

  return count;
}

// VALID TRIANGLE NUMBER (optimal) --> O(n^2)
function triangleNumber(arr: number[]): number {
  arr.sort((a: number, b: number) => a - b);
  let count: number = 0;

  for (let k = arr.length - 1; k > 1; k++) {
    let left: number = 0;
    let right: number = k - 1;

    while (left < right) {
      if (arr[left] + arr[right] > arr[k]) {
        count += right - left;
        right--;
      } else {
        left++;
      }
    }
  }

  return count;
}

// SORT COLORS (brute force) --> O(n) time and O(1) space
// counting sort - here we use to count the number of 0's, 1's and 2's and then in second loop just add(update) the number of 0's, 1's and 2's on their right position in the array

// SORT COLORS (better) --> O(n) time and O(1) space
// two pass swap - here firstly count the number of 0's in the array(store then in a variable let say "write") and swap then all zeroes in the starting so 0's are sorted. Then start another loop from "write" to the end and check if the number is 2 then swap it with the end pointer so now all the 2's are sorted. (Hence, the array is sorted)

// SORT COLORS (optimal) --> O(n) time and O(1) space --> DUTCH FLAG METHOD
function sortColors(arr: number[]): void {
  const n: number = arr.length;
  let low: number = 0;
  let mid: number = 0;
  let high: number = n - 1;

  while (mid <= high) {
    if (arr[mid] == 0) {
      [arr[low], arr[mid]] = [arr[mid], arr[low]];
      low++;
      mid++;
    } else if (arr[mid] == 1) {
      mid++;
    } else {
      [arr[mid], arr[high]] = [arr[high], arr[mid]];
      high--;
    }
  }
}

// MOVE ZEROES (brute force) --> O(n) time and O(n) space
function moveZeroes0(arr: number[]): void {
  const n: number = arr.length;
  const aux: number[] = new Array(n).fill(0);
  let write: number = 0;

  for (let i = 0; i < n; i++) {
    if (arr[i] != 0) {
      aux[write++] = arr[i];
    }
  }

  for (let i = 0; i < n; i++) {
    arr[i] = aux[i];
  }
}

// MOVE ZEROES (brute force) --> O(n) time and O(1) space
function moveZeroes(arr: number[]): void {
  let slow: number = 0;

  for (let fast = 0; fast < arr.length; fast++) {
    if (arr[fast] != 0) {
      [arr[slow], arr[fast]] = [arr[fast], arr[slow]];
      slow++;
    }
  }
}

// TRAPPING RAIN WATER (optimal) --> O(n)
function trap(arr: number[]): number {
  let left: number = 0;
  let right: number = arr.length - 1;
  let maxL = 0;
  let maxR = 0;
  let total = 0;

  while (left < right) {
    if (arr[left] < arr[right]) {
      if (arr[left] >= maxL) {
        maxL = arr[left];
      } else {
        total += maxL - arr[left];
      }
      left++;
    } else {
      if (arr[right] >= maxR) {
        maxR = arr[right];
      } else {
        total += maxR - arr[right];
      }
      right--;
    }
  }

  return total;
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

  // CONTAINER WITH MOST WATER
  const height: number[] = [1, 8, 6, 2, 5, 4, 8, 3, 7];
  const maxAreaResult: number = maxArea(height);
  console.log(maxAreaResult);

  // VALID TRIANGLE NUMBER
  const triangle: number[] = [2, 2, 3, 4];
  const validTriangles: number = triangleNumber(triangle);
  console.log(validTriangles);

  // MOVE ZEROES
  const nonZeroArr: number[] = [0, 1, 0, 3, 12];
  moveZeroes(nonZeroArr);
  console.log(nonZeroArr);

  // SORT COLORS
  const colors: number[] = [2, 0, 2, 1, 1, 0];
  sortColors(colors);
  console.log(colors);

  // TRAPPING RAIN WATER
  const rainWater: number[] = [0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1];
  const trapResult: number = trap(rainWater);
  console.log(trapResult);
}

main();
