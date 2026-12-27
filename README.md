# PassGen — CLI Random Password Generator in C++17

A **C++17** command-line (CLI) password generator that creates customizable, high-entropy random passwords across up to 9 character groups. It uses a generic bag-sampling architecture (`Bag<T>`) backed by `std::mt19937` to ensure balanced group distribution and minimize character repetition, with optional entropy and strength analysis.

## Features

- **9 configurable character groups:** combine lowercase letters, uppercase letters, digits, logograms, punctuation, quotes, slashes, math symbols, and braces — or enable all of them at once with `-a`.
- **Flexible CLI flags:** supports both long flags (`--upper`, `--digits`) and grouped short flags (e.g., `-ludov`).
- **Balanced group distribution (`Bag<T>`):** draws characters from a randomized bag of active character groups so every selected group is evenly represented and characters do not repeat until their pool is exhausted and reset.
- **Length enforcement (`--len` & `-f`):** defaults to 7 characters (lowercase if no group is specified). When more groups are selected than the requested length, `passgen` automatically expands the length to include every group — unless `-f` / `--force` is passed to enforce the exact requested length.
- **Entropy & strength analysis (`-v`):** calculates distinct character variability, password entropy in bits ($L \times \log_2(N)$), and a 6-tier quality rating (`Very Weak`, `Weak`, `Good`, `Strong`, `Very Strong`, `Excellent`).
- **Input validation:** catches invalid flags, missing lengths, and non-positive values, printing clear diagnostics alongside the usage guide.

## Project Structure

```text
.
├── CMakeLists.txt
├── README.md
└── src/
    ├── main.cpp                # Application entry point
    ├── run_opts.hpp            # RunningOptions class declaration (CLI state & validation)
    ├── run_opts.cpp            # Argument parsing, validation, and usage help output
    ├── bag.hpp                 # Generic Bag<T> template class declaration
    ├── bag.cpp                 # Random sampling without replacement and bag reset logic
    ├── createPassword.hpp      # Password generation namespace interface
    └── createPassword.cpp      # Group assembly, password generation, entropy, and quality rating
```

## Prerequisites

- A **C++17**-compatible compiler (e.g., `g++` or `clang++`).
- **CMake 4.0+** (optional, for automated builds via `CMakeLists.txt`).

## Building

### Using CMake

```bash
cmake -S . -B build
cmake --build build
```

The compiled binary will be placed at `build/passgen`.

### Direct compilation with `g++`

```bash
g++ -std=c++17 -O3 -Wall -pedantic src/main.cpp -o passgen
```

## Usage

```bash
./passgen [<Options>]
```

### Options

| Option | Description |
| :--- | :--- |
| `--len N` | Sets the password length (default: `7`). |
| `-f`, `--force` | Enforces the exact requested length even when more groups than `N` are selected. |
| `-l`, `--lower` | Adds lowercase letters (`a-z`). Enabled by default if no group is specified. |
| `-u`, `--upper` | Adds uppercase letters (`A-Z`). |
| `-d`, `--digits` | Adds numeric digits (`0-9`). |
| `-o`, `--logograms` | Adds logograms (`# $ % & @ ^ ` ~`). |
| `-p`, `--punctuation` | Adds punctuation (`. , ; :`). |
| `-q`, `--quotes` | Adds quotes (`' "`). |
| `-s`, `--slashes` | Adds slashes and dashes (`/ \ \| _ -`). |
| `-m`, `--math` | Adds math symbols (`* + ! ? =`). |
| `-b`, `--braces` | Adds brackets and braces (`( [ { ) ] }`). |
| `-a`, `--all-groups` | Enables all 9 character groups. |
| `-v`, `--verbose` | Displays variability, quality rating, and entropy in bits alongside the password. |
| `-h`, `--help` | Displays the usage guide. |

### Examples

Generate a default 7-character lowercase password:

```bash
./passgen
```

Generate a 16-character password with lowercase, uppercase, digits, and logograms in verbose mode:

```bash
./passgen --len 16 -ludov
```

Generate a 20-character password using all 9 character groups:

```bash
./passgen --len 20 -a -v
```

### Sample Output (`-v`)

```text
-- Welcome to passgen v 1.0, © UFRN --

>>> The generated password is: 
xL$5%8Scw7@Y&Up4
>>> Variability (distinct characters in the password) is: 16
Password quality: Strong
Entropy: 98 bits.
```

## Password Generation & Security Model

To avoid predictable patterns or unbalanced character distributions, `passgen` uses a two-level generic `Bag<T>` structure powered by `std::random_device` and the Mersenne Twister engine (`std::mt19937`):

1. Each active character group is wrapped in its own `Bag<char>`, and all active group bags are placed inside a top-level `Bag<Bag<char>>`.
2. On each step, a group is drawn at random without replacement, and a character is drawn at random from that group without replacement.
3. Once all active groups have contributed a character (or an individual group runs out of characters), the corresponding bag automatically resets, ensuring maximum variability and balanced representation across groups.

## Authors

- **Olavo Henrique Duarte Gomes** — [GitHub](https://github.com/OlavoGomes) · [LinkedIn](https://www.google.com/search?q=https%3A%2F%2Fwww.linkedin.com%2Fin%2Folavogomesdev)
- **Cauã Bezerra Balduino** — [GitHub](https://github.com/CauaBezerra) 
