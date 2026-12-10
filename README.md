# College Projects

Projects from the BS Computer Science program at the University of Negros Occidental–Recoletos (UNO-R), College of Information Technology.

## Projects

| Project | Course | Stack | Summary |
| --- | --- | --- | --- |
| [Newick CFG Parser](projects/newick-cfg-parser/) | Automata and Compiler Theories and Formal Languages (CSP20253X) | Python 3.11, standard library only | Validates Newick-format phylogenetic trees with a context-free grammar and a pushdown automaton, with no parsing or automata libraries. Includes grammar simplification, Chomsky and Greibach normal forms, CYK, DFA minimisation, Myhill–Nerode and a pumping-lemma check. 112 catalogued test cases, all passing. |

## Study notes

| Notes | Course | Covers |
| --- | --- | --- |
| [Automata Final Term Study Guide](study-notes/automata-final-study-guide/) | Automata and Compiler Theories and Formal Languages | Leftmost and rightmost derivations, parse trees, CFG simplification, regular grammar and finite automaton conversion, shift-reduce parsing, FIRST and FOLLOW sets, LL(1) tables, predictive parsing |

## Repository layout

```
projects/       one folder per project, each with its own README
study-notes/    course review material
```

## Notes

Group projects list every member and their assigned area in the project's own README. The Newick CFG Parser was copied here from its original repository; its full commit history stays there.
