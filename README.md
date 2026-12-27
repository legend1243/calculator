# Calculator

A lightweight cli calculator 'toy' written in C that parses and evaluates mathematical expressions using **Shunting Yard Algorithm** and evaluate the postfix generated into results.

## Features and stuff
 - operators: support `+`, `-`, `*`, `/`, `^`, and parentheses `( )`
 - constants: hardcoded constants `E` and `PI`.
 - datatypes: support both integer and floats(require prefix `f`)

## How to use
 - type math expressions into the tool.
 - press q to exit

## Limitations
- No consecutive operators:** e.g., `1+-2`
- No negative exponents:** e.g., `2^-3`


### Example Expressions
```text
3 + 4 * 2 / ( 1 - 5 ) ^ 2
f2.5 * 4 + 1
2 * PI
```
![Example results](./image%20assets/example%20results.png)