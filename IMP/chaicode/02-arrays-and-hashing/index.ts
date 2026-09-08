// TWO SUM
function twoSum(arr: number[], target: number): number[] {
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

// CONTAINS DUPLICATE (brute force) --> O(n^2) time and O(1) space
function containsDuplicate0(arr: number[]): boolean {
  for (let i = 0; i < arr.length; i++) {
    for (let j = i + 1; j < arr.length; j++) {
      if (arr[i] === arr[j]) {
        return true;
      }
    }
  }
  return false;
}

// CONTAINS DUPLICATE (optimal) --> O(n) time and O(n) space
function containsDuplicate1(arr: number[]): boolean {
  const seen: Set<number> = new Set();

  for (let i = 0; i < arr.length; i++) {
    if (seen.has(arr[i])) {
      return true;
    }
    seen.add(arr[i]);
  }
  return false;
}

// CONTAINS DUPLICATE (more optimal) --> O(n) time and O(1) space
function containsDuplicate(arr: number[]): boolean {
  arr.sort((a: number, b: number) => a - b);

  for (let i = 0; i < arr.length - 1; i++) {
    if (arr[i] == arr[i + 1]) {
      return true;
    }
  }

  return false;
}

// VALID ANAGRAM (optimal) --> O(n)
function isAnagram(s: string, t: string): boolean {
  if (s.length != t.length) return false;

  const freq: number[] = new Array(26).fill(0);

  for (let i = 0; i < s.length; i++) {
    freq[s.charCodeAt(i) - 97]++;
    freq[t.charCodeAt(i) - 97]--;
  }

  for (const count of freq) {
    if (count !== 0) {
      return false;
    }
  }

  return true;
}

// GROUP ANAGRAMS (brute force) --> O(n.k log k) time and O(n.k) space
function groupAnagrams0(arr: string[]): string[][] {
  const map = new Map<string, string[]>();

  for (const s of arr) {
    const key = s.split("").sort().join("");

    if (!map.has(key)) {
      map.set(key, []);
    }
    map.get(key)!.push(s);
  }

  return Array.from(map.values());
}

// GROUP ANAGRAMS (optimal) --> O(n.k) time and O(n.k) space
function groupAnagrams(arr: string[]): string[][] {
  const map = new Map<string, string[]>();

  for (const s of arr) {
    const count = new Array(26).fill(0);

    for (let i = 0; i < s.length; i++) {
      count[s.charCodeAt(i) - 97]++;
    }

    const key = count.join(",");

    if (!map.has(key)) {
      map.set(key, []);
    }
    map.get(key)!.push(s);
  }

  return Array.from(map.values());
}

// TOP K FREQUENCY (brute force) --> O(n log n) time and O(n) space
function topKFrequency0(nums: number[], k: number): number[] {
  const count = new Map<number, number>();
  for (const num of nums) {
    count.set(num, (count.get(num) || 0) + 1);
  }

  const sorted = Array.from(count.entries()).sort((a, b) => b[1] - a[1]);

  const result: number[] = [];
  for (let i = 0; i < k; i++) {
    result.push(sorted[i][0]);
  }
  return result;
}

// TOP K FREQUENCY (optimal) --> O(n) time and O(n) space
function topKFrequency(nums: number[], k: number): number[] {
  const count = new Map<number, number>();
  for (const num of nums) {
    count.set(num, (count.get(num) || 0) + 1);
  }

  const buckets: number[][] = Array.from({ length: nums.length + 1 }, () => []);

  for (const [num, freq] of count.entries()) {
    buckets[freq].push(num);
  }

  const result: number[] = [];
  for (let i = buckets.length - 1; i >= 0; i--) {
    for (const num of buckets[i]) {
      result.push(num);
      if (result.length === k) {
        return result;
      }
    }
  }

  return result;
}

// PRODUCT OF ARRAY EXCEPT SELF (brute force) --> O(n^2) time and O(1) space
function productExceptSelf0(arr: number[]): number[] {
  const n: number = arr.length;
  const ans = new Array(n).fill(1);

  for (let i = 0; i < n; i++) {
    for (let j = 0; j < n; j++) {
      if (i !== j) {
        ans[i] *= arr[j];
      }
    }
  }

  return ans;
}

// PRODUCT OF ARRAY EXCEPT SELF (optimal) --> O(n) time and O(1) space
function productExceptSelf(arr: number[]): number[] {
  const n: number = arr.length;
  const ans: number[] = new Array(n).fill(1);

  let prefix: number = 1;
  for (let i = 0; i < n; i++) {
    ans[i] = prefix;
    prefix *= arr[i];
  }

  let suffix: number = 1;
  for (let i = n - 1; i >= 0; i--) {
    ans[i] *= suffix;
    suffix *= arr[i];
  }

  return ans;
}

// LONGEST CONSECUTIVE SEQUENCE (brute force) --> O(n log n) time and O(n) space
function longestConsecutive0(arr: number[]): number {
  arr.sort((a: number, b: number) => a - b);

  let streak: number = 1;
  let best: number = 1;

  for (let i = 1; i < arr.length; i++) {
    if (arr[i] === arr[i - 1] + 1) {
      streak++;
    } else {
      streak = 1;
    }
    best = Math.max(best, streak);
  }

  return best;
}

// LONGEST CONSECUTIVE SEQUENCE (optimal) --> O(n) time and O(n) space
function longestConsecutive(arr: number[]): number {
  const numSet = new Set(arr);
  let best = 0;

  for (const n of numSet) {
    if (!numSet.has(n - 1)) {
      let length = 1;

      while (numSet.has(n + length)) {
        length++;
      }

      best = Math.max(length, best);
    }
  }

  return best;
}

// ENCODE AND DECODE STRINGS (optimal) --> O(n) time and O(1) space
function encode(strs: string[]): string {
  let encodedString = "";
  for (const w of strs) {
    encodedString += `${w.length}#${w}`;
  }
  return encodedString;
}

function decode(s: string): string[] {
  const result: string[] = [];
  let ptr = 0;

  while (ptr < s.length) {
    const j = s.indexOf("#", ptr);
    const length = parseInt(s.substring(ptr, j), 10);
    const word = s.substring(j + 1, j + 1 + length);
    result.push(word);
    ptr = j + 1 + length;
  }

  return result;
}

// INTERSECTION OF TWO ARRAYS (optimal) --> O(n + m) time and O(n) space
function intersection(nums1: number[], nums2: number[]): number[] {
  const set1: Set<number> = new Set(nums1);
  const resultSet: Set<number> = new Set();

  for (const num of nums2) {
    if (set1.has(num)) {
      resultSet.add(num);
    }
  }

  return Array.from(resultSet);
}

// DISTRIBUTE CANDIES (optimal) --> O(n) time and O(n) space
function distributeCandies(candies: number[]): number {
  const uniqueCandies: Set<number> = new Set(candies);
  return Math.min(uniqueCandies.size, Math.floor(candies.length / 2));
}

function main() {
  // TWO SUM
  const twoSumArr: number[] = [6, 4, 67, 34, 23, 12];
  const target: number = 16;
  const twoSumIndex: number[] = twoSum(twoSumArr, target);
  console.log(twoSumIndex);

  // CONTAINS DUPLICATE
  const findDuplicateArr: number[] = [1, 2, 3, 4, 5, 6, 5, 8, 9, 10];
  const hasDuplicate: boolean = containsDuplicate(findDuplicateArr);
  console.log(hasDuplicate);

  // VALID ANAGRAM
  const s: string = "anagram";
  const t: string = "nagaram";
  const isAnagramValid: boolean = isAnagram(s, t);
  console.log(isAnagramValid);

  // GROUP ANAGRAMS
  const groupAnagramsArr: string[] = ["eat", "tea", "tan", "ate", "nat", "bat"];
  const groupedAnagrams: string[][] = groupAnagrams(groupAnagramsArr);
  for (const group of groupedAnagrams) {
    console.log(group);
  }

  // TOP K FREQUENCY
  const frequencies: number[] = [1, 1, 1, 2, 2, 3];
  const k: number = 2;
  const topFrequencies: number[] = topKFrequency(frequencies, k);
  console.log(topFrequencies);

  // PRODUCT OF ARRAY EXCEPT SELF
  const numsArr: number[] = [1, 2, 3, 4];
  const productArr: number[] = productExceptSelf(numsArr);
  console.log(productArr);

  // LONGEST CONSECUTIVE SEQUENCE
  const seqArr: number[] = [100, 4, 200, 1, 2, 3];
  const longestSeq: number = longestConsecutive(seqArr);
  console.log(longestSeq);

  // ENCODE AND DECODE STRINGS
  const encodeDecodeArr: string[] = [
    "Hello",
    "World",
    "This",
    "Is",
    "A",
    "Test",
  ];
  const encodedString: string = encode(encodeDecodeArr);
  console.log(`Encoded String: ${encodedString}`);
  const decodedStrings: string[] = decode(encodedString);
  console.log("Decoded Strings: ", decodedStrings.join(" "));

  // INTERSECTION OF TWO ARRAYS
  const nums1: number[] = [1, 2, 2, 1];
  const nums2: number[] = [2, 2];
  const intersectionArr: number[] = intersection(nums1, nums2);
  console.log(`Intersection: ${intersectionArr}`);

  // DISTRIBUTE CANDIES
  const candies: number[] = [1, 1, 2, 2, 3, 3];
  const maxCandies: number = distributeCandies(candies);
  console.log(`Max Candies: ${maxCandies}`);
}

main();
