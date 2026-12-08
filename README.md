# Wordle Solver Bot (C++)

A C++ Wordle solver and simulation engine powered by **Information Theory** and **Shannon Entropy** to select high-information guesses and evaluate bot performance across simulated games.

## Project Architecture & Modules

The codebase is organized into clear, single-responsibility modules:

- **`wordleSolverBot.cpp`** — Application entry point (`main`) that wires together the dictionary, game engine, and solver bot to run interactive solving or batch simulations.
- **`dictionary` (`dictionary.h` / `dictionary.cpp`)** — Manages loading, storing, and filtering valid Wordle candidate and guess words.
- **`wordleEngine` (`wordleEngine.h` / `wordleEngine.cpp`)** — Implements core Wordle game mechanics, guess validation, and pattern/feedback generation (exact match, misplaced letter, and absent letter states).
- **`wordleBot` (`wordleBot.h` / `wordleBot.cpp`)** — Implements the decision-making strategy using information theory to score candidate guesses and narrow down the remaining solution space after each turn.
- **`WordleOptBot/`** — Optimization / experimentation module for exploring solver improvements and performance tuning.

## How the Bot Thinks: Entropy & Information Theory

Instead of guessing randomly or relying solely on trial-and-error matching, `wordleBot` treats each guess as an **information channel** that partitions the remaining possible secret words into feedback patterns:

1. **Candidate Filtering:** After each guess and its feedback pattern, words inconsistent with the observed clues are eliminated from the active candidate set.
2. **Pattern Distribution:** For a candidate guess $g$, the bot evaluates how the remaining possible solutions split across all possible feedback outcomes (e.g., green/yellow/gray combinations).
3. **Shannon Entropy Scoring:** The expected information gain (entropy) of guessing $g$ is computed as:

   $$H(g) = -\sum_{p} P(p) \log_2 P(p)$$

   where $P(p)$ is the probability (proportion of remaining valid solutions) producing feedback pattern $p$.
4. **Optimal Next Guess:** Guesses with higher entropy are favored because they are expected to shrink the remaining solution set faster on average, reaching the target word within the allowed attempts more reliably.

## Simulation & Results (`botSimulation.csv`)

Running the simulation mode executes automated games and exports detailed run data to **`botSimulation.csv`** (including game outcomes, attempt counts, and solving traces for analysis).

- **Simulated Win Rate:** **~95%** across simulation runs.

## Build & Run (Visual Studio / C++)

1. Open the solution/project files in **Visual Studio** (or compile the `.cpp` files with a C++17/C++20 compiler).
2. Ensure word list files (such as `words.txt`) are accessible from the working directory.
3. Build and run `wordleSolverBot.cpp` to execute the solver and generate/update `botSimulation.csv`.
