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

function main() {
  // MAXIMUM AVERAGE SUBARRAY I
  const arrRange: number[] = [1, 12, -5, -6, 50, 3];
  const kNo: number = 4;
  const maxAvg = findMaxAverage(arrRange, kNo);
  console.log(maxAvg);

  // MAXIMUM SUM OF DISTINCT SUBARRAYS WITH LENGTH K
  const arr1: number[] = [1, 5, 4, 2, 9, 9, 9];
  const k: number = 3;
  const maxSubArr: number = maximumSubarraySum(arr1, k);
  console.log(maxSubArr);
}

main();
