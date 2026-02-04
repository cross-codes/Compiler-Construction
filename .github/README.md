<div align="center">
<h1>🏔️ Compiler-Construction </h1>

</div>

---

# Prerequisites

Make sure you have `make`, `git` and `gcc` installed on your machine before you start.
You should look up how to install them if you don't have them on your system, using an appropriate package manager,
like `winget` (Windows), or `brew` (MacOS)

Everything I've listed below needs to be run on the terminal. On windows, this would be the
Windows Terminal, and on MacOS, this would be ITerm2/Terminal.app

---

# How do I get this repository on my machine?

First, navigate to some folder where you want to store a new `Compiler-Construction`
folder containing all of these files you see above.

Then, run this command on your terminal:

```bash
git clone https://github.com/cross-codes/Compiler-Construction.git
```

If it is asking for your credentials (maybe this is the first time you are using git on your system?),
please look up the instructions on setting it up on the internet.

You'll know this has worked correctly when you have a `Compiler-Construction` folder with all these files in it

---

# How do I contribute?

I've used a bit of an anti-pattern here when it comes to regular git workflows.
Each of you have a branch with your name. Please work on your own branches only.

First switch to your branch. For example, sania would do:

```bash
git checkout sania
```

Afterwards, get the latest changes from the `master` branch. This branch contains all the code
that is guaranteed to work / prototypical.

```bash
git pull origin master
```

Next, do your work. For example, the lexer needs only the switch cases to be implemented.

Afterwards, do the usual commit and push loop:

```bash
git add . # This adds all of your new changes to be tracked by git
git commit -m "Write some commit message here" # This adds a commit message
git push origin <branch-name> # This updates the repo on GitHub as well
```

Once you are done, send a message, and I will merge into master once verified. We can discuss on the group too

---

# Lexer details

The PDF of the DFA is attached in this repository, It is the same one uploaded on the group.

Most of the code is self explanatory. I have used an OOP like approach because (i) it guarantees that we
will not be labelled for plagiarism (who even thinks of using OOP in C?), and (ii) OOP is good.

The file you'll have to edit is `src/Lexer/lexer_t.c`. Comments for every function are provided in their associated
header files (`.h` files).

You'll have to write code for each of your cases (state number). Be sure to update the code for case 0 that takes you to the associated state in the first place!

The main function with the enormous switch cases is the `next_token` function. This simply returns the next token.

Notice how there is a function called `dumpf`. This does our job of writing the tokens into a new file.

`next_token` is designed to simply return TOKENS. Only when it encounters an error is when the function performs the side effect of printing to `stderror` (look at case ERROR_STATE). All the other functions handle printing the lexeme and so on.

I have implemented the branch for `<`. Notice how only the cases corresponding to accept states return a token.

I have also implemented the branches corresponding to states 35 - 40. Notice how we do actions corresponding to the action table.

I'd recommend you trace through from 0 to these two branches and see how I've written things. I may have made mistakes too!

You also need to keep building the lexeme as you progress through states because other functions can't just handle the token; they also need the lexeme.

---

# Changes from the original DFA

One of the actions corresponding to numbers was to convert the string into a number. This is not necessary, because
we are ultimately printing the data, and hence everything can be strings. Luckily this compiler construction project does not include a code-generation phase, so we don't have to actually enforce number-like behaviour (group operations like +, -, \*, / will never be tested)

---

# How do I compile and test my code?

I made a makefile that does everything for you!

Simply run `make`, This will handle all the includes, all the weird C macro expansions I've done, and create a clean executable called `compiler`. You can run this from your terminal using:

```bash
./compiler <src_file> <dst_file>
```

(On windows, you'd use `./compiler.exe`)

These two arguments are useful for testing! Simply modify the testcases file and enter some random text that you want tokenized. Then pass some new file (I have res.txt in this repo) for `dst_file` and see what the tokenizer did!

This is great for your workflow and for testing. See my `testcases.txt` file, and then see my `res.txt` file. The latter is what the program created. You'll see that the lexer even points out an error for `b1` (run the executable to see this!). See if the rest of the results match as expected.

---

# Pro tips (So you don't die like me)

Building Lexemes: Always update the lexeme buffer:

```c
lx->curr_lxm[lex_len++] = c; lx->curr_lxm[lex_len] = '\0';
```

Moving States: Use `CALL(lx->dfa, go_to, NEXT_STATE);` followed immediately by `continue;`.

Accepting: If your state is an "Accepting State," use return TK_WHATEVER;. No `continue` is needed after a `return`.

Retracting: If your state is an "Other" transition, remember to `CALL(lx->reader, retract, 1);` before returning!

---

# What states do I contribute to?

Even if they don't look it, this is an equal workload split!

Sania: 41 - 50, 58, 23

Avni: 51 - 54, 34, 19 - 22

Shaswat: 55 - 57, 1 - 12

Nandini: 31 - 33, 13 - 18

---

Project started on: 04/02/2026
