# Assignment 4 — Decision-Tree Learning (Car Evaluation)

A **decision-tree classifier** built from scratch and applied to the UCI **Car
Evaluation** dataset, comparing attribute-selection criteria and strategies. See
the [specification](spec/CSE318_Assignment-4.pdf).

## Approach

The tree is grown recursively by choosing a splitting attribute according to a
**parameterized selection criterion**:

- **Information Gain** (entropy reduction)
- **Gini impurity** reduction

and one of two **selection strategies**:

- **Best** — always pick the highest-scoring attribute.
- **Top-3 random** — pick randomly among the three best attributes (adds
  variance / reduces overfitting to a single greedy choice).

The dataset (1728 instances, 6 categorical attributes: `buying`, `maint`,
`doors`, `persons`, `lug_boot`, `safety`) is split **80% train / 20% test**, and
the experiment is repeated **20 times** with fresh random splits. The reported
metric is **average test accuracy**, cross-tabulated over {Info Gain, Gini} ×
{Best, Top-3 random}.

## Results

See [`results/2005048_performance_result.pdf`](results/2005048_performance_result.pdf)
for the average-accuracy table over 20 runs.

## Layout

| Path | Role |
|------|------|
| [`src/main.cpp`](src/main.cpp) | Loads data, runs the 20× train/test experiment, prints the accuracy table. |
| [`src/decision_tree.{cpp,h}`](src/decision_tree.cpp) | Tree construction, Info-Gain / Gini scoring, selection strategies, prediction. |
| [`src/car.{cpp,h}`](src/car.cpp) | Car-record parsing / representation. |
| [`dataset/`](dataset/) | UCI Car Evaluation data (`car.data`, `car.names`, `car.c45-names`). |

## Build & Run

```bash
g++ -std=c++17 -O2 src/*.cpp -o dtree
./dtree dataset/car.data
```
