# nlsprite.c: a whole unoptimised library file, exact (2026-12-24)

`ct1-us/src/nlsprite.c` is the NAOMI library's sprite file in the US version of Crazy Taxi 1, `0C07C690-0C07DB1C`: 26 functions, 5,260 bytes, all exact.

Options: `-optimize=0 -pic=1 -macsave=1`. `-pic=1` gives the `bsrf` calls. Its neighbour, the sound driver, needs `+r32`. The release shows
in `/ 32`: 5.1r03 and later divide in place, 5.0 and 5.1r01 call `_divls`.

## What decided the bytes

| Sign in the game | C |
|---|---|
| `bra` over nothing in front of `if (x > 255)` | `if (x < 0) { x = 0; }` and then `if (x > 255) { x = 255; }` with an unsigned `x`: the first test is impossible and only its jump stays. `else if` does not fit |
| `bra` over nothing behind an `if` block | `else { }` |
| the address of a global is loaded before the value that goes into it | the global is an array element (`spr_screen[0]`), not a variable of its own |
| a `float` copied through an integer register | a union of `float` and `Uint32`, copied through the integer member |
| the first `& ~3` constant is used again by the second one | the pointer is a `char *` that is cast to an integer and back |
| `bt` to a `bra` instead of one `bf` | `if (a) { } else { ... }` |
| a function that ends without the second exit | it is `void`, although its twins return a value |
| one scratch register off in a call | the parameter is a pointer to the first member (`Uint32 *`), not to the struct |

## Pitfall

Score such files without the constant pools. SHC writes a pool after every `bra`, and a scorer that counts pool words shows 5 to 45 errors in functions
that are exact.
