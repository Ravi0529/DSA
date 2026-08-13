// MAXIMUM AVERAGE SUBARRAY I (brute force) --> O(n.k) time and O(1) space
function findMaxAverage0(arr: number[], k: number): number {
  let maxAvg = -Infinity;
  const n = arr.length;
  for (let i = 0; i <= n - k; i++) {
    let currentSum = 0;
    for (let j = i; j < i + k; j++) {
      currentSum += arr[j];
    }

    const currentAvg = currentSum / k;
    maxAvg = Math.max(maxAvg, currentAvg);
  }

  return maxAvg;
}

// MAXIMUM AVERAGE SUBARRAY I (optimal) --> O(n) time and O(1) space
function findMaxAverage(arr: number[], k: number): number {
  let currSum: number = 0;
  for (let i = 0; i < k; i++) {
    currSum += arr[i];
  }

  let maxSum: number = currSum;
  for (let i = k; i < arr.length; i++) {
    currSum += arr[i] - arr[i - k];
    maxSum = Math.max(currSum, maxSum);
  }

  return maxSum / k;
}

// MAXIMUM SUM OF DISTINCT SUBARRAYS WITH LENGTH K (brute force) --> O(n.k) time and O(k) space
function maximumSubarraySum0(arr: number[], k: number): number {
  let maxSum = 0;
  const n = arr.length;

  for (let i = 0; i <= n - k; i++) {
    const window = new Set<number>();
    let currentSum = 0;
    let isValid = true;

    for (let j = i; j < i + k; j++) {
      if (window.has(arr[j])) {
        isValid = false;
        break;
      }
      window.add(arr[j]);
      currentSum += arr[j];
    }

    if (isValid) {
      maxSum = Math.max(maxSum, currentSum);
    }
  }

  return maxSum;
}

// MAXIMUM SUM OF DISTINCT SUBARRAYS WITH LENGTH K (optimal) --> O(n) time and O(k) space
function maximumSubarraySum(arr: number[], k: number): number {
  let maxSum: number = 0;
  let currSum: number = 0;
  let window = new Set<number>();
  let left: number = 0;

  for (let right = 0; right < arr.length; right++) {
    while (window.has(arr[left]) || right - left + 1 > k) {
      currSum -= arr[left];
      window.delete(arr[left]);
      left++;
    }

    currSum += arr[right];
    window.add(arr[left]);

    if (right - left + 1 === k) {
      maxSum = Math.max(currSum, maxSum);
    }
  }

  return maxSum;
}

// MAXIMUM POINTS YOU CAN OBTAIN FROM CARDS (optimal) --> O(n) time and O(1) space
function maxScore(arr: number[], k: number): number {
  let leftSum = 0;
  let rightSum = 0;
  let maxSum = 0;

  for (let i = 0; i < k; i++) {
    leftSum += arr[i];
  }

  maxSum = leftSum;
  let rightIndex = arr.length - 1;

  for (let i = k - 1; i >= 0; i--) {
    leftSum -= arr[i];
    rightSum += arr[rightIndex];
    rightIndex--;

    maxSum = Math.max(maxSum, leftSum + rightSum);
  }

  return maxSum;
}

// LONGEST SUBSTRING WITHOUT REPEATING CHARACTERS (brute force (using set)) --> O(n) time and O(min(n, m)) space
function lengthOfLongestSubstring0(s: string): number {
  let maxLen = 0;

  for (let i = 0; i < s.length; i++) {
    const seen = new Set<string>();

    for (let j = i; j < s.length; j++) {
      if (seen.has(s[j])) {
        break;
      }
      seen.add(s[j]);
      maxLen = Math.max(maxLen, j - i + 1);
    }
  }

  return maxLen;
}

// LONGEST SUBSTRING WITHOUT REPEATING CHARACTERS (better) --> O(n) time and O(min(n, m)) space
function lengthOfLongestSubstring1(s: string): number {
  const window = new Set<string>();
  let left = 0;
  let maxLen = 0;

  for (let right = 0; right < s.length; right++) {
    while (window.has(s[right])) {
      window.delete(s[left]);
      left++;
    }

    window.add(s[right]);
    maxLen = Math.max(maxLen, right - left + 1);
  }

  return maxLen;
}

// LONGEST SUBSTRING WITHOUT REPEATING CHARACTERS (optimal) --> O(n) time and O(charset) space
function lengthOfLongestSubstring(s: string): number {
  const last = new Map<string, number>();
  let maxLen = 0;
  let L = 0;

  for (let R = 0; R < s.length; R++) {
    const char = s[R];
    const lastSeen = last.get(char);

    if (lastSeen !== undefined && lastSeen >= L) {
      L = lastSeen + 1;
    }
    last.set(char, R);

    maxLen = Math.max(maxLen, R - L + 1);
  }

  return maxLen;
}

// LONGEST REPEATING CHARACTER REPLACEMENT (brute force) --> O(n^2) time and O(26) space
function characterReplacement0(s: string, k: number): number {
  const n = s.length;
  let ans = 0;

  for (let i = 0; i < n; i++) {
    const freq = new Array(26).fill(0);
    let maxFreq = 0;

    for (let j = i; j < n; j++) {
      const idx = s.charCodeAt(j) - 65;
      freq[idx]++;

      maxFreq = Math.max(maxFreq, freq[idx]);

      const window = j - i + 1;

      if (window - maxFreq <= k) {
        ans = Math.max(ans, window);
      }
    }
  }

  return ans;
}

// LONGEST REPEATING CHARACTER REPLACEMENT (optimal) --> O(n) time and O(26) space
function characterReplacement(s: string, k: number): number {
  const freq = new Array(26).fill(0);

  let left = 0;
  let maxFreq = 0;
  let ans = 0;

  for (let right = 0; right < s.length; right++) {
    const idx = s.charCodeAt(right) - 65;
    freq[idx]++;

    maxFreq = Math.max(maxFreq, freq[idx]);

    while (right - left + 1 - maxFreq > k) {
      freq[s.charCodeAt(left) - 65]--;
      left++;
    }

    ans = Math.max(ans, right - left + 1);
  }

  return ans;
}

// MINIMUM WINDOW SUBSTRING (optimal) --> O(|s| + |t|) time and O(|t|) space
function minimumWindowString(s: string, t: string): string {
  if (s.length === 0 || t.length === 0) return "";

  const need = new Map<string, number>();
  for (let i = 0; i < t.length; i++) {
    const char = t[i];
    need.set(char, (need.get(char) || 0) + 1);
  }

  const required = need.size;
  let have = 0;
  const window = new Map<string, number>();

  let left = 0;
  let minLen = Infinity;
  let minStart = 0;

  for (let right = 0; right < s.length; right++) {
    const char = s[right];
    window.set(char, (window.get(char) || 0) + 1);

    if (need.has(char) && window.get(char) === need.get(char)) {
      have++;
    }

    while (have === required) {
      if (right - left + 1 < minLen) {
        minLen = right - left + 1;
        minStart = left;
      }

      const leftChar = s[left];
      window.set(leftChar, window.get(leftChar)! - 1);

      if (need.has(leftChar) && window.get(leftChar)! < need.get(leftChar)!) {
        have--;
      }
      left++;
    }
  }

  return minLen === Infinity ? "" : s.substring(minStart, minStart + minLen);
}

// PERMUTATION IN STRING (optimal) --> O(n) time and O(k) space
function checkInclusion(s1: string, s2: string): boolean {
  const k = s1.length;
  const n = s2.length;
  if (k > n) return false;

  const target = new Array(26).fill(0);
  const window = new Array(26).fill(0);

  for (let i = 0; i < k; i++) {
    target[s1.charCodeAt(i) - 97]++;
    window[s2.charCodeAt(i) - 97]++;
  }

  const isMatch = () => {
    for (let i = 0; i < 26; i++) {
      if (target[i] !== window[i]) return false;
    }
    return true;
  };

  if (isMatch()) return true;

  for (let right = k; right < n; right++) {
    window[s2.charCodeAt(right) - 97]++;
    window[s2.charCodeAt(right - k) - 97]--;

    if (isMatch()) return true;
  }

  return false;
}

// SLIDING WINDOW MAXIMUM (optimal) --> O(n) time and O(1) space
function maxSlidingWindow(nums: number[], k: number): number[] {
  const ans: number[] = [];
  const dq: number[] = [];
  let head = 0;

  for (let i = 0; i < nums.length; i++) {
    while (dq.length > head && nums[dq[dq.length - 1]] <= nums[i]) {
      dq.pop();
    }

    dq.push(i);

    if (dq[head] <= i - k) {
      head++;
    }
    if (i >= k - 1) {
      ans.push(nums[dq[head]]);
    }
  }

  return ans;
}

function main() {
  // MAXIMUM AVERAGE SUBARRAY I
  const arrRange: number[] = [1, 12, -5, -6, 50, 3];
  const k1: number = 4;
  const maxAvg = findMaxAverage(arrRange, k1);
  console.log(maxAvg);

  // MAXIMUM SUM OF DISTINCT SUBARRAYS WITH LENGTH K
  const arr1: number[] = [1, 5, 4, 2, 9, 9, 9];
  const k2: number = 3;
  const maxSubArr: number = maximumSubarraySum(arr1, k2);
  console.log(maxSubArr);

  // MAXIMUM POINTS YOU CAN OBTAIN FROM CARDS
  const cardPoints: number[] = [1, 2, 3, 4, 5, 6, 1];
  const k3: number = 3;
  const finalScore: number = maxScore(cardPoints, k3);
  console.log(finalScore);

  // LONGEST SUBSTRING WITHOUT REPEATING CHARACTERS
  const alphabets: string = "abcabcbb";
  const longestSubStr: number = lengthOfLongestSubstring(alphabets);
  console.log(longestSubStr);

  // LONGEST REPEATING CHARACTER REPLACEMENT
  const chars: string = "AABABABBAA";
  const charReplacement: number = characterReplacement(chars, 1);
  console.log(charReplacement);

  // MINIMUM WINDOW SUBSTRING
  const s: string = "BANCFERSNBVASEF";
  const t: string = "ABC";
  const minWindow: string = minimumWindowString(s, t);
  console.log(minWindow);

  // PERMUTATION IN STRING
  const s1: string = "ab";
  const s2: string = "eidbaooo";
  const isPermutation: boolean = checkInclusion(s1, s2);
  console.log(isPermutation);

  // SLIDING WINDOW MAXIMUM
  const numsArr: number[] = [1, 3, -1, 3, 5, 6, 7];
  const k4: number = 3;
  const maxOutputs: number[] = maxSlidingWindow(numsArr, k4);
  console.log(maxOutputs);
}

main();
