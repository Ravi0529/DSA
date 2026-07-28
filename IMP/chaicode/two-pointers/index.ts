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
}

main();
