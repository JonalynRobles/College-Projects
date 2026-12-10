# Automata Final Term Study Guide

*Automata and Compiler Theories and Formal Languages (CSP20253X), Final
Term review, SY 2026–2027.*

## How to use this guide in 3 hours

The memo lists 8 skills that the quiz and the Final Exam are built on.
Every one of them is a **procedure**: you are given a grammar or an
automaton and asked to carry out steps and show your work. You don't
need to understand the whole course to score well. You need to be able
to run these 8 procedures on paper.

For each part: read the rules, follow the worked example line by line,
then cover the answer and redo it yourself. Only open the matching video
if a step still doesn't make sense (watch at 1.5x, from the start of the
video, since some links jump to a timestamp).

| Time       | Part                                        | Goal                                                          |
|------------|---------------------------------------------|---------------------------------------------------------------|
| 0:00–0:15  | Part 0: Vocabulary                          | Know what a grammar, terminal, nonterminal and production are |
| 0:15–0:40  | Part 1: Derivations and parse trees         | Write leftmost and rightmost derivations, draw a parse tree   |
| 0:40–1:15  | Part 2: CFG simplification                  | Remove null productions, unit productions, useless symbols    |
| 1:15–1:35  | Part 3: Regular grammar and finite automata | Convert in both directions                                    |
| 1:35–1:40  | Break                                       | Stand up, drink water                                         |
| 1:40–1:55  | Part 4: Shift-reduce parsing                | Fill a stack / input / action table                           |
| 1:55–2:25  | Part 5: FIRST and FOLLOW                    | Compute both sets with the rules                              |
| 2:25–2:45  | Part 6: LL(1) parsing table                 | Fill the table and spot conflicts                             |
| 2:45–3:00  | Part 7: Predictive parsing                  | Trace the stack until accept                                  |
| Extra time | Practice set                                | Answers are at the end of the doc                             |

## Part 0: Vocabulary you need first

- **Grammar G = (V, T, P, S).** V is the set of nonterminals (variables,
  written in capitals: S, A, B, E). T is the set of terminals (the
  actual symbols of strings: a, b, 0, 1, id, +). P is the set of
  productions (rules). S is the start symbol.
- **Production** A → α means "A can be replaced by α". A → a \| b is
  shorthand for two productions, A → a and A → b.
- **ε (epsilon)** is the empty string. A → ε is a **null production**.
- **Derivation**: a sequence of replacements starting from S. One step
  is written ⇒, many steps ⇒\*. Each in-between string is a **sentential
  form**.
- **Context-free grammar (CFG)**: every production has exactly one
  nonterminal on the left side.
- **Regular grammar**: a restricted CFG. Right-linear form: A → aB, A →
  a, or A → ε (at most one nonterminal, always at the right end).
  Left-linear form puts the nonterminal at the left end: A → Ba.
- **Finite automaton (FA)** M = (Q, Σ, δ, q0, F): states Q, input
  alphabet Σ, transition function δ, start state q0, set of final
  (accepting) states F. Regular grammars and finite automata describe
  exactly the same languages, which is why you can convert between them.
- **Parser**: a program that checks if a string belongs to a grammar's
  language. **Top-down** parsers start from S and expand (LL(1),
  predictive parsing). **Bottom-up** parsers start from the string and
  reduce back to S (shift-reduce).

## Part 1: Leftmost and rightmost derivations, and parse trees

Videos 1, 8, 9, 10, 11.

### Rules

- **Leftmost derivation (LMD)**: at every step, replace the **leftmost**
  nonterminal in the current string.
- **Rightmost derivation (RMD)**: at every step, replace the
  **rightmost** nonterminal.
- The memo says to "show each production application and identify the
  nonterminal replaced at every step". The safest format is a table with
  columns: step, sentential form, nonterminal replaced, production used.
- **Universality of leftmost derivations** (Video 1): if a string can be
  derived at all, it can be derived using only leftmost steps (and also
  using only rightmost steps). The order in which you replace
  nonterminals does not change which strings the grammar generates.
  Every parse tree corresponds to exactly one LMD and exactly one RMD.
- **Ambiguous grammar**: some string has two different parse trees,
  which is the same as having two different LMDs.

### Worked example 1

Grammar: E → E + E \| E \* E \| id. String: **id + id \* id**

**Leftmost derivation**

| Step | Sentential form | Nonterminal replaced  | Production used |
|------|-----------------|-----------------------|-----------------|
| 0    | E               | (start)               |                 |
| 1    | E + E           | E (the only one)      | E → E + E       |
| 2    | id + E          | first E               | E → id          |
| 3    | id + E \* E     | E (the only one left) | E → E \* E      |
| 4    | id + id \* E    | first E               | E → id          |
| 5    | id + id \* id   | last E                | E → id          |

**Rightmost derivation**

| Step | Sentential form | Nonterminal replaced | Production used |
|------|-----------------|----------------------|-----------------|
| 0    | E               | (start)              |                 |
| 1    | E + E           | E                    | E → E + E       |
| 2    | E + E \* E      | rightmost E          | E → E \* E      |
| 3    | E + E \* id     | rightmost E          | E → id          |
| 4    | E + id \* id    | rightmost E          | E → id          |
| 5    | id + id \* id   | last E               | E → id          |

Both derivations give the same parse tree:

```
          E
        / | \
       E  +  E
       |   / | \
      id  E  *  E
          |     |
         id    id
```

This grammar is **ambiguous**: you could also start with E → E \* E and
get a second tree with \* at the root. If an exam question asks "is the
grammar ambiguous?", showing two different LMDs (or two trees) for one
string is the proof.

### Worked example 2

Grammar: S → aAS \| a, A → SbA \| SS \| ba. String: **aabbaa**

**LMD:** S ⇒ aAS ⇒ aSbAS ⇒ aabAS ⇒ aabbaS ⇒ aabbaa

(Productions used: S → aAS, A → SbA, S → a, A → ba, S → a)

**RMD:** S ⇒ aAS ⇒ aAa ⇒ aSbAa ⇒ aSbbaa ⇒ aabbaa

(Productions used: S → aAS, S → a, A → SbA, A → ba, S → a)

```
        S
      / | \
     a  A  S
      / | \  \
     S  b  A  a
     |    / \
     a   b   a
```

### How to build a parse tree from a derivation

1.  The root is the start symbol.
2.  Go through the derivation one step at a time. For each step A → X1
    X2 ... Xn, give the node A the children X1, X2, ..., Xn in order,
    left to right.
3.  For an LMD, you always expand the leftmost unexpanded nonterminal
    leaf. For an RMD, the rightmost one. For an unambiguous grammar both
    give the same final tree; only the order of drawing differs.
4.  Check: reading the leaves left to right (the **yield**) must give
    exactly the input string. ε leaves are skipped.

## Part 2: Simplifying (cleaning up) a CFG

Videos 2, 3, 4, 5.

The goal is an equivalent grammar with no wasted rules. Do the three
removals in this order: **(1) null productions, (2) unit productions,
(3) useless symbols**. Each earlier step can create new problems for the
later ones, so this order means you only go through once. If your class
materials use a different order, follow the class.

### 2.1 Removing null (ε) productions

1.  **Find the nullable nonterminals.** A is nullable if A → ε, or if A
    → B1B2...Bk where every Bi is nullable. Repeat until nothing new is
    added.
2.  **Rewrite every production.** For each production containing
    nullable symbols, add every version you get by deleting any
    combination of those nullable symbols (keep the original too).
3.  **Delete all A → ε productions.** Never add a new A → ε while doing
    step 2.
4.  If the start symbol S was nullable, the new grammar generates the
    same language minus ε. Some books then add a new start S0 → S \| ε
    to keep ε.

**Worked example.** S → ABAC, A → aA \| ε, B → bB \| ε, C → c

Nullable: A (A → ε), B (B → ε). C is not, so S is not.

S → ABAC has three nullable positions: A (first), B, A (second). Remove
every combination:

| Removed              | Result         |
|----------------------|----------------|
| nothing              | ABAC           |
| first A              | BAC            |
| B                    | AAC            |
| second A             | ABC            |
| first A and B        | AC             |
| first A and second A | BC             |
| B and second A       | AC (duplicate) |
| all three            | C              |

**Answer:**

S → ABAC \| BAC \| AAC \| ABC \| AC \| BC \| C  
A → aA \| a  
B → bB \| b  
C → c

### 2.2 Removing unit productions

A unit production has a single nonterminal on the right: A → B.

1.  For each nonterminal A, list every B that A can reach using only
    unit productions (A ⇒ B ⇒ C ... ).
2.  For each such B, copy B's **non-unit** productions into A.
3.  Delete all the unit productions.

**Worked example.** S → 0A \| 1B \| C, A → 0S \| 00, B → 1 \| A, C → 01

Unit productions: S → C and B → A.

- S reaches C by units. C's non-unit productions: 01. So S gets 01.
- B reaches A by units. A's non-unit productions: 0S, 00. So B gets 0S
  and 00.

**Answer:**

S → 0A \| 1B \| 01  
A → 0S \| 00  
B → 1 \| 0S \| 00  
C → 01

Notice C can no longer be reached from S. That is a useless symbol,
which the next step removes.

### 2.3 Removing useless symbols

A symbol is useless if it is **non-generating** (it can never turn into
a string of terminals) or **unreachable** (it can never appear in a
derivation from S).

1.  **First remove non-generating symbols.** Every terminal is
    generating. A nonterminal is generating if it has a production whose
    right side is made only of generating symbols. Repeat until nothing
    new is added. Delete every production that uses a non-generating
    symbol.
2.  **Then remove unreachable symbols.** Start from S. Anything on the
    right side of a reachable nonterminal's production is reachable.
    Repeat. Delete the productions of every unreachable nonterminal.

**The order matters.** Example: S → AB \| a, A → b.

- Correct order: B has no productions, so it is non-generating. Delete S
  → AB. Now S → a, A → b. Then A is unreachable, delete it. Final: **S →
  a**.
- Wrong order: if you check reachability first, S, A and B are all
  reachable, so nothing is deleted. Then you delete B and S → AB, and
  you are left with A → b, which is useless but still there.

**Worked example.** S → aS \| A \| C, A → a, B → aa, C → aCb

- Generating: A (A → a), B (B → aa), S (S → A). C is not generating,
  since every C production contains C again. Delete C and S → C.
- Now S → aS \| A, A → a, B → aa. Reachable from S: S, A. B is
  unreachable. Delete it.

**Answer:** S → aS \| A, A → a. (If you also remove the unit production
S → A, you get S → aS \| a.)

## Part 3: Regular grammar and finite automaton conversion

Videos 6, 7.

### 3.1 Regular grammar to finite automaton (right-linear grammar)

1.  Make one state for each nonterminal. The start symbol's state is the
    start state.
2.  Add one extra final state, call it F.
3.  For each A → aB, draw a transition from A to B on a.
4.  For each A → a, draw a transition from A to F on a.
5.  For each A → ε, make A a final state.

**Worked example.** S → aS \| bA, A → bA \| a

| Production | Transition              |
|------------|-------------------------|
| S → aS     | δ(S, a) = S (loop on S) |
| S → bA     | δ(S, b) = A             |
| A → bA     | δ(A, b) = A (loop on A) |
| A → a      | δ(A, a) = F             |

States {S, A, F}, start S, final {F}. The language is a\*b+a: some a's,
at least one b, then one a.

```
   a         b
  ┌─┐       ┌─┐
  ▼ │   b   ▼ │   a
→ (S) ────→ (A) ────→ ((F))
```

Double parentheses mean a final state.

### 3.2 Finite automaton to regular grammar

1.  Make one nonterminal for each state. The start state becomes the
    start symbol.
2.  For each transition from p to q on a, write p → aq.
3.  For each final state q, write q → ε. (Alternative that avoids ε: for
    each transition from p to a final state q on a, also write p → a.)

**Worked example.** DFA with states q0 (start) and q1 (final):

| State         | on 0 | on 1 |
|---------------|------|------|
| → q0          | q0   | q1   |
| \* q1 (final) | q1   | q0   |

**Answer (with ε):** Q0 → 0Q0 \| 1Q1, Q1 → 0Q1 \| 1Q0 \| ε

**Answer (without ε):** Q0 → 0Q0 \| 1Q1 \| 1, Q1 → 0Q1 \| 1Q0 \| 0

This accepts strings with an odd number of 1s.

**Left-linear grammars** (A → Ba): one standard method is to reverse
every right side to get a right-linear grammar, build its FA, then
reverse the FA (flip all arrows, swap start and final states). Check
which method your class used if this comes up.

## Part 4: Bottom-up parsing with shift-reduce

Video 12.

### Rules

- Use a stack that starts with \$ and an input that ends with \$.
- **Shift**: move the next input symbol onto the stack.
- **Reduce**: if the top of the stack matches the right side of a
  production (a **handle**), pop it and push the left side.
- **Accept**: the stack is \$S (start symbol only) and the input is \$.
- **Error**: no shift or reduce is possible.
- A **shift-reduce conflict** is when both a shift and a reduce are
  possible. A **reduce-reduce conflict** is when two different
  reductions are possible.
- Reading the reductions from the bottom of your table up gives a
  rightmost derivation. That is why shift-reduce is called "rightmost
  derivation in reverse".

The memo asks you to trace three columns: **stack, remaining input,
action**.

### Worked example

Grammar: E → E + T \| T, T → T \* F \| F, F → (E) \| id. Input: **id \*
id**

| Stack      | Input       | Action            |
|------------|-------------|-------------------|
| \$         | id \* id \$ | shift             |
| \$ id      | \* id \$    | reduce F → id     |
| \$ F       | \* id \$    | reduce T → F      |
| \$ T       | \* id \$    | shift             |
| \$ T \*    | id \$       | shift             |
| \$ T \* id | \$          | reduce F → id     |
| \$ T \* F  | \$          | reduce T → T \* F |
| \$ T       | \$          | reduce E → T      |
| \$ E       | \$          | accept            |

Why not reduce E → T at row 4 (stack \$ T)? Because the next input is
\*, and T \* F needs the T to still be on the stack. A useful habit:
before reducing, look at the next input symbol and ask whether the
reduction still lets you finish the string.

## Part 5: FIRST and FOLLOW sets

Video 13. These are needed for Parts 6 and 7, so do not skip this.

### FIRST rules

FIRST(X) = the set of terminals that can appear first in any string
derived from X.

1.  If X is a terminal, FIRST(X) = {X}.
2.  If X → ε, add ε to FIRST(X).
3.  If X → Y1 Y2 ... Yk: add FIRST(Y1) without ε. If Y1 can be ε, also
    add FIRST(Y2) without ε. Keep going while the symbols can be ε. If
    all of Y1 ... Yk can be ε, add ε.

### FOLLOW rules

FOLLOW(A) = the set of terminals that can appear immediately to the
right of A. FOLLOW never contains ε.

1.  Put \$ in FOLLOW(start symbol).
2.  For A → αBβ: add FIRST(β) without ε to FOLLOW(B).
3.  For A → αB, or A → αBβ where β can be ε: add everything in FOLLOW(A)
    to FOLLOW(B).

Work through the productions repeatedly until no set changes.

### Worked example (the standard expression grammar)

E → T E'  
E' → + T E' \| ε  
T → F T'  
T' → \* F T' \| ε  
F → ( E ) \| id

| Nonterminal | FIRST     | FOLLOW           |
|-------------|-----------|------------------|
| E           | { (, id } | { ), \$ }        |
| E'          | { +, ε }  | { ), \$ }        |
| T           | { (, id } | { +, ), \$ }     |
| T'          | { \*, ε } | { +, ), \$ }     |
| F           | { (, id } | { \*, +, ), \$ } |

**Where each FOLLOW comes from (write this reasoning in your answer):**

- FOLLOW(E): \$ because E is the start symbol; ) from F → ( E ).
- FOLLOW(E'): E' is at the end of E → T E', so it gets FOLLOW(E) = { ),
  \$ }.
- FOLLOW(T): in E → T E', T is followed by E', so add FIRST(E') without
  ε = { + }. E' can be ε, so also add FOLLOW(E) = { ), \$ }.
- FOLLOW(T'): T' is at the end of T → F T', so it gets FOLLOW(T).
- FOLLOW(F): in T → F T', add FIRST(T') without ε = { \* }. T' can be ε,
  so add FOLLOW(T) = { +, ), \$ }.

### Before building an LL(1) table: two fixes

- **Left recursion** (A → Aα \| β) breaks top-down parsing. Replace it
  with A → βA' and A' → αA' \| ε. That is how E → E + T \| T became E →
  T E', E' → + T E' \| ε.
- **Left factoring**: if A → ab \| ac share a prefix, rewrite as A →
  aA', A' → b \| c.

## Part 6: Building an LL(1) parsing table

Video 14.

### Rules

Rows are nonterminals. Columns are terminals plus \$. For each
production A → α:

1.  For each terminal a in FIRST(α), put A → α in cell M\[A, a\].
2.  If ε is in FIRST(α), put A → α in M\[A, b\] for every b in FOLLOW(A)
    (including \$ if it is there).
3.  Empty cells are errors.
4.  If any cell gets **two or more** productions, that is a **conflict**
    and the grammar is **not LL(1)**.

### Worked example (same grammar as Part 5)

|        | id       | \+          | \*           | (         | )      | \$     |
|--------|----------|-------------|--------------|-----------|--------|--------|
| **E**  | E → T E' |             |              | E → T E'  |        |        |
| **E'** |          | E' → + T E' |              |           | E' → ε | E' → ε |
| **T**  | T → F T' |             |              | T → F T'  |        |        |
| **T'** |          | T' → ε      | T' → \* F T' |           | T' → ε | T' → ε |
| **F**  | F → id   |             |              | F → ( E ) |        |        |

How the ε entries were placed: E' → ε goes under FOLLOW(E') = { ), \$ }.
T' → ε goes under FOLLOW(T') = { +, ), \$ }. No cell has two entries, so
this grammar is LL(1).

### Spotting a conflict

Grammar S → aA \| ab, A → c. FIRST(aA) = {a} and FIRST(ab) = {a}, so
M\[S, a\] gets both S → aA and S → ab. Conflict, so not LL(1). Left
factoring fixes it: S → aS', S' → A \| b.

Other common causes: left recursion, and an ε-production A → ε where
FOLLOW(A) overlaps FIRST of another A production.

## Part 7: Predictive (LL(1)) parsing with a stack

Video 15.

### Rules

- Start: stack is \$ E (start symbol on top), input is the string
  followed by \$.
- If the top of stack is a **terminal** and it equals the current input
  symbol: **match** (pop it and move to the next input symbol). If it
  doesn't equal it: error.
- If the top is a **nonterminal** A and the current input is a: look up
  M\[A, a\]. If it holds A → X1 X2 ... Xn, pop A and push Xn ... X2 X1,
  so that X1 ends up on top (**push the right side in reverse**). For A
  → ε, just pop A. If the cell is empty: error.
- **Accept** when the stack is \$ and the input is \$.

The memo asks you to trace **stack, input, production chosen, and final
outcome**.

### Worked example: input id + id \* id

Stack is written with the top on the right.

| Stack         | Input            | Action       |
|---------------|------------------|--------------|
| \$ E          | id + id \* id \$ | E → T E'     |
| \$ E' T       | id + id \* id \$ | T → F T'     |
| \$ E' T' F    | id + id \* id \$ | F → id       |
| \$ E' T' id   | id + id \* id \$ | match id     |
| \$ E' T'      | \+ id \* id \$   | T' → ε       |
| \$ E'         | \+ id \* id \$   | E' → + T E'  |
| \$ E' T +     | \+ id \* id \$   | match +      |
| \$ E' T       | id \* id \$      | T → F T'     |
| \$ E' T' F    | id \* id \$      | F → id       |
| \$ E' T' id   | id \* id \$      | match id     |
| \$ E' T'      | \* id \$         | T' → \* F T' |
| \$ E' T' F \* | \* id \$         | match \*     |
| \$ E' T' F    | id \$            | F → id       |
| \$ E' T' id   | id \$            | match id     |
| \$ E' T'      | \$               | T' → ε       |
| \$ E'         | \$               | E' → ε       |
| \$            | \$               | **accept**   |

Final outcome: the string is **accepted**. The productions in the Action
column, read top to bottom, form a leftmost derivation of the string.
That is the link back to Part 1.

## Practice set

Try each one on paper before checking the answers in the next section.

1.  Grammar S → AB, A → aA \| a, B → bB \| b. Give the LMD and RMD of
    **aabb**, and draw the parse tree.
2.  Remove null productions: S → aSb \| aAb, A → bA \| ε.
3.  Remove useless symbols: S → AB \| CA, A → a, B → BC \| AB, C → aB \|
    b.
4.  Convert to an FA: S → 0A \| 1S, A → 1S \| 0.
5.  Convert this DFA to a regular grammar: states p (start), q (final).
    δ(p, a) = q, δ(p, b) = p, δ(q, a) = q, δ(q, b) = p.
6.  Shift-reduce parse **32423** with E → 2E2 \| 3E3 \| 4.
7.  Compute FIRST and FOLLOW: S → aBDh, B → cC, C → bC \| ε, D → EF, E →
    g \| ε, F → f \| ε.
8.  Is S → iEtS \| iEtSeS \| a, E → b LL(1)? Why or why not?

## Practice answers

**1.** LMD: S ⇒ AB ⇒ aAB ⇒ aaB ⇒ aabB ⇒ aabb. RMD: S ⇒ AB ⇒ AbB ⇒ Abb ⇒
aAbb ⇒ aabb.

```
         S
       /   \
      A     B
     / \   / \
    a   A b   B
        |     |
        a     b
```

**2.** Nullable: A. S → aSb \| aAb \| ab, A → bA \| b.

**3.** Generating: A (A → a), C (C → b), S (S → CA). B is not
generating: both B productions contain B. Delete B and every production
using it: S → CA, A → a, C → b. Reachable from S: C, A. Answer: **S →
CA, A → a, C → b**.

**4.** States S (start), A, F (final). δ(S, 0) = A, δ(S, 1) = S, δ(A, 1)
= S, δ(A, 0) = F.

**5.** P → aQ \| bP, Q → aQ \| bP \| ε (or without ε: P → aQ \| bP \| a,
Q → aQ \| bP \| a). Language: strings over {a, b} ending in a.

**6.**

| Stack  | Input   | Action         |
|--------|---------|----------------|
| \$     | 32423\$ | shift          |
| \$3    | 2423\$  | shift          |
| \$32   | 423\$   | shift          |
| \$324  | 23\$    | reduce E → 4   |
| \$32E  | 23\$    | shift          |
| \$32E2 | 3\$     | reduce E → 2E2 |
| \$3E   | 3\$     | shift          |
| \$3E3  | \$      | reduce E → 3E3 |
| \$E    | \$      | accept         |

**7.**

| Nonterminal | FIRST       | FOLLOW      |
|-------------|-------------|-------------|
| S           | { a }       | { \$ }      |
| B           | { c }       | { g, f, h } |
| C           | { b, ε }    | { g, f, h } |
| D           | { g, f, ε } | { h }       |
| E           | { g, ε }    | { f, h }    |
| F           | { f, ε }    | { h }       |

Key steps: FOLLOW(B) = FIRST(D) without ε, plus h because D can be ε.
FOLLOW(C) = FOLLOW(B) because C is at the end of B → cC. FOLLOW(E) =
FIRST(F) without ε, plus FOLLOW(D) because F can be ε.

**8.** No. Both S productions starting with i have FIRST = {i}, so M\[S,
i\] gets two entries. Even after left factoring (S → iEtSS' \| a, S' →
eS \| ε), M\[S', e\] gets both S' → eS and S' → ε, because e is in
FOLLOW(S'). This is the "dangling else" problem.

## Exam checklist

- Show every intermediate step. The memo says your written work must
  show how you got the answer, so a correct final answer alone may lose
  points.
- Derivations: one replacement per line, and name the nonterminal and
  production used.
- Simplification: state the nullable / generating / reachable sets
  before rewriting.
- FIRST and FOLLOW: never put ε in a FOLLOW set; always put \$ in FOLLOW
  of the start symbol.
- LL(1) table: ε-productions go under FOLLOW, not FIRST. Two entries in
  one cell means "not LL(1)".
- Predictive parsing: push right sides in reverse. Shift-reduce: reduce
  only when it still lets you finish.

## Video links from the memo

| No. | Topic                                                                                            | Part in this guide |
|-----|--------------------------------------------------------------------------------------------------|--------------------|
| 1   | [Universality of Leftmost Derivations](https://www.youtube.com/watch?v=vM9vkD0OdVw&t=690s)       | Part 1             |
| 2   | [Cleaning-Up Context-Free Grammars](https://www.youtube.com/watch?v=V6m1uRUUZT0&t=107s)          | Part 2             |
| 3   | [Removing Useless Symbols](https://www.youtube.com/watch?v=l2vy8qtIFh8&t=1490s)                  | Part 2.3           |
| 4   | [Reduction of Null Productions](https://www.youtube.com/watch?v=JWo25Mzr8xw&t=10s)               | Part 2.1           |
| 5   | [Removal of Unit Productions](https://www.youtube.com/watch?v=XnemTPtfa38&t=759s)                | Part 2.2           |
| 6   | [Convert Regular Grammar to Finite Automaton](https://www.youtube.com/watch?v=5V_PIXi_XAs&t=68s) | Part 3.1           |
| 7   | [Convert Finite Automaton to Regular Grammar](https://www.youtube.com/watch?v=9lnpjUA0oFk)       | Part 3.2           |
| 8   | [Leftmost Derivation (LMD)](https://www.youtube.com/watch?v=OUEUxg95G7c&t=4s)                    | Part 1             |
| 9   | [Rightmost Derivation (RMD)](https://www.youtube.com/watch?v=851yARoOopc)                        | Part 1             |
| 10  | [Parse Tree Using LMD](https://www.youtube.com/watch?v=JKOlACyzwLA&t=162s)                       | Part 1             |
| 11  | [Parse Tree Using RMD](https://www.youtube.com/watch?v=oTQqrNdNGC4&t=70s)                        | Part 1             |
| 12  | [Shift-Reduce Parsing](https://www.youtube.com/watch?v=Bjakt5-kk_c&t=3s)                         | Part 4             |
| 13  | [Computing FIRST and FOLLOW Sets](https://www.youtube.com/watch?v=NRPWlBJLldU)                   | Part 5             |
| 14  | [Constructing an LL(1) Parsing Table](https://www.youtube.com/watch?v=foRTyJezOfY&t=260s)        | Part 6             |
| 15  | [Predictive Parsing Using a Stack](https://www.youtube.com/watch?v=paHEbO0o5F4)                  | Part 7             |
