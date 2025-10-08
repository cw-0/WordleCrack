# WORDLE-SOLVER

A simple C++ program that fetches the official New York Times Wordle of the day and visually “cracks” it letter by letter in the terminal.

This project uses [nlohmann/json](https://github.com/nlohmann/json) for parsing the JSON response and `curl` to retrieve the puzzle data.

---

## How It Works

1. The program gets the current date from your system clock.  
2. It builds a request to the NYT Wordle API:
> https://www.nytimes.com/svc/wordle/v2/YYYY-MM-DD.json
3. It runs that request using `curl` and parses the response to extract the day’s solution.  
4. It then “brute-forces” each letter visually in the terminal, displaying progress with colored output.

---

## Requirements

- C++20 or newer  
- `curl` command-line tool installed and accessible in your PATH  
- A terminal that supports ANSI color codes  

---

## Building

Run the following commands from the project root:

```bash
mkdir build
cd build
cmake ..
make
```
This creates an executable named `WORDLE-SOLVER` inside the `build` directory.

## Running
From the `build` directory:
```./WORDLE-SOLVER```

## File Structure
```
.
├── CMakeLists.txt
├── include/
│   └── json.hpp
└── src/
    └── main.cpp
```

### Notes
* This project uses the NYT public Wordle endpoint, which may change in the future.
* The animation is purely cosmetic; the actual solution is parsed directly from the API.
* It’s meant for fun and learning purposes (JSON parsing, system calls, and terminal animation).

### License
This project is released under the MIT License. See `LICENSE` for details
