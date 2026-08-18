// VALID PARENTHESES (brute force) --> O(n^2) time and O(n) space
function isValid0(s: string): boolean {
  let length = -1;

  // Keep looping as long as the string length is shrinking
  while (s.length !== length) {
    length = s.length;
    s = s.replace("()", "");
    s = s.replace("[]", "");
    s = s.replace("{}", "");
  }

  return s.length === 0;
}

// VALID PARENTHESES (optimal) --> O(n) time and O(n) space
function isValid(s: string): boolean {
  const stack: string[] = [];
  const map: Record<string, string> = {
    ")": "(",
    "}": "{",
    "]": "[",
  };

  for (let i = 0; i < s.length; i++) {
    const char = s[i];

    if (map[char]) {
      const topElement = stack.length > 0 ? stack.pop() : "#";

      if (map[char] !== topElement) {
        return false;
      }
    } else {
      stack.push(char);
    }
  }

  return stack.length === 0;
}

// DECODED STRING (optimal) --> O(output) time and O(output) or O(n) space
function decodeString(s: string): string {
  const counts: number[] = [];
  const strings: string[] = [];

  let currentString = "";
  let k = 0;

  for (let i = 0; i < s.length; i++) {
    const ch = s[i];

    if (ch >= "0" && ch <= "9") {
      k = k * 10 + parseInt(ch, 10);
    } else if (ch === "[") {
      counts.push(k);
      strings.push(currentString);
      k = 0;
      currentString = "";
    } else if (ch === "]") {
      const prevString = strings.pop()!;
      const count = counts.pop()!;

      currentString = prevString + currentString.repeat(count);
    } else {
      currentString += ch;
    }
  }

  return currentString;
}

// LONGEST VALID PARENTHESES (optimal) --> O(n) time and space
function longestValidParentheses(s: string): number {
  const stack: number[] = [-1];
  let best = 0;

  for (let i = 0; i < s.length; i++) {
    if (s[i] == "(") {
      stack.push(i);
    } else {
      stack.pop();

      if (stack.length === 0) {
        stack.push(i);
      } else {
        best = Math.max(best, i - stack[stack.length - 1]);
      }
    }
  }

  return best;
}

// DAILY TEMPERATURES (optimal) --> O(n) time and space
function dailyTemperatures(temp: number[]): number[] {
  const n: number = temp.length;
  let ans: number[] = new Array(n).fill(0);
  let stack: number[] = [];

  for (let i = 0; i < n; i++) {
    while (stack.length > 0 && temp[stack[stack.length - 1]] < temp[i]) {
      const j = stack.pop();

      if (j === undefined) {
        continue;
      }

      ans[j] = i - j;
    }
    stack.push(i);
  }

  return ans;
}

// LARGEST RECTANGLE IN HISTOGRAM (optimal) --> O(n) time and space
function largestRectangleArea(arr: number[]): number {
  let stack: number[] = [];
  let maxArea: number = 0;
  const n: number = arr.length;

  for (let i = 0; i <= n; i++) {
    let currHeight = i == n ? 0 : arr[i];

    while (stack.length > 0 && currHeight < arr[stack.length - 1]) {
      const h = arr[stack.pop()!];
      const w = stack.length === 0 ? i : i - stack[stack.length - 1] - 1;

      maxArea = Math.max(maxArea, h * w);
    }
  }

  return maxArea;
}

function main() {
  // VALID PARENTHESES
  const parentheses: string = "[({})]";
  const isValidStr: boolean = isValid(parentheses);
  console.log(isValidStr);

  // DECODED STRING
  const str1: string = "3[a2[c]]";
  const decodedStr: string = decodeString(str1);
  console.log(decodedStr);

  // LONGEST VALID PARENTHESES
  const str2: string = ")()())";
  const longestParentheses: number = longestValidParentheses(str2);
  console.log(longestParentheses);

  // DAILY TEMPERATURES
  const temp: number[] = [73, 74, 75, 71, 69, 72, 76, 73];
  const tempResult: number[] = dailyTemperatures(temp);
  console.log(tempResult);

  // LARGEST RECTANGLE IN HISTOGRAM
  const hist: number[] = [2, 1, 5, 6, 2, 3];
  const largestArea: number = largestRectangleArea(hist);
  console.log(largestArea);
}

main();
