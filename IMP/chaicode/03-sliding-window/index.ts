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

function main() {
  // MAXIMUM AVERAGE SUBARRAY I
  const arrRange: number[] = [1, 12, -5, -6, 50, 3];
  const kNo: number = 4;
  const maxAvg = findMaxAverage(arrRange, kNo);
  console.log(maxAvg);
}

main();
