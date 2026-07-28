// LINEAR SEARCH
function linearSearch(arr: number[], target: number): number {
  const n: number = arr.length;
  for (let i = 0; i < n; i++) {
    if (arr[i] === target) {
      return i;
    }
  }
  return -1;
}

// BINARY SEARCH
function binarySearch(arr: number[], target: number): number {
  const n: number = arr.length;
  let low: number = 0;
  let high: number = n - 1;

  while (low <= high) {
    const mid: number = Math.floor(low + (high - low) / 2);
    if (arr[mid] === target) {
      return mid;
    } else if (arr[mid] > target) {
      high = mid - 1;
    } else {
      low = mid + 1;
    }
  }
  return -1;
}

// TWO CRYSTAL BALL PROBLEM
function twoCrystalBallProblem(breaks: boolean[]): number {
  const jumpAmount: number = Math.floor(Math.sqrt(breaks.length));

  let i = jumpAmount;
  for (; i < breaks.length; i += jumpAmount) {
    if (breaks[i]) {
      break;
    }
  }

  i -= jumpAmount;

  for (let j = 0; j < jumpAmount && i < breaks.length; j++, i++) {
    if (breaks[i]) {
      return i;
    }
  }

  return -1;
}

// BUBBLE SORT
function bubbleSort(arr: number[]): void {
  const n: number = arr.length;
  let swapped: boolean;

  for (let i = 0; i < n - 1; i++) {
    swapped = false;

    for (let j = 0; j < n - i - 1; j++) {
      if (arr[j] > arr[j + 1]) {
        [arr[j], arr[j + 1]] = [arr[j + 1], arr[j]];
        swapped = true;
      }
    }
    if (!swapped) {
      break;
    }
  }
}

// QUICK SORT
function partition(arr: number[], low: number, high: number): number {
  const pivot: number = arr[low];

  let i = low;
  let j = high;

  while (i < j) {
    while (arr[i] <= pivot && i <= high - 1) {
      i++;
    }
    while (arr[j] > pivot && j >= low + 1) {
      j--;
    }

    if (i < j) {
      [arr[i], arr[j]] = [arr[j], arr[i]];
    }
  }

  [arr[low], arr[j]] = [arr[j], arr[low]];
  return j;
}

function quickSort(arr: number[], low: number, high: number): void {
  if (low < high) {
    let pIndex: number = partition(arr, low, high);

    quickSort(arr, low, pIndex - 1);
    quickSort(arr, pIndex + 1, high);
  }
}

function main() {
  // LINEAR SEARCH
  const ls: number[] = [3, 6, 2, 5, 7];
  const lsIndex: number = linearSearch(ls, 6);
  console.log(lsIndex);

  // BINARY SEARCH
  const bs: number[] = [1, 3, 5, 6, 8];
  const bsIndex: number = binarySearch(bs, 5);
  console.log(bsIndex);

  // TWO CRYSTAL BALL PROBLEM
  const twoCrystalBall: boolean[] = [
    false,
    false,
    false,
    false,
    true,
    true,
    true,
    true,
    true,
  ];
  const ballBreakingIndex: number = twoCrystalBallProblem(twoCrystalBall);
  console.log(ballBreakingIndex);

  // BUBBLE SORT
  const bsort: number[] = [5, 4, 3, 2, 1];
  bubbleSort(bsort);
  console.log(bsort);

  // QUICK SORT
  const qsort: number[] = [5, 4, 3, 2, 1];
  const n: number = qsort.length;
  quickSort(qsort, 0, n - 1);
  console.log(qsort);
}

main();
