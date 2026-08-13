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

function main() {
  // VALID PARENTHESES
  const parentheses: string = "[({})]";
  const isValidStr: boolean = isValid(parentheses);
  console.log(isValidStr);
}

main();
