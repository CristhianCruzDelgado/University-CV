# Theory

Notes, slides and other theory documents kept in this repository. The website does not link to this folder.

## Layout

One folder for each subject, with the same name as in `assets/projects/`. Inside it, when there is more than one kind of document:

- `slides/`: slides of the lecturers.
- `readings/`: articles and book chapters.
- `notebooks/`: example notebooks of the lecturers.
- `student-presentations/`: presentations made by groups of students, with their slides and, when they have it, example code.

The documents keep their original language. File and folder names are in English, in lowercase kebab-case.

The slides that do not name their subject, such as the ones on clustering and classification trees, are in `intelligent-data-processing/`. Search, introductory machine learning and neural networks are in `artificial-intelligence/`, and natural language processing is in `advanced-artificial-intelligence/`.

## Notebooks

The notebooks read their data from a `data/` folder next to them, which is not included:

| Notebook | Data files |
| --- | --- |
| `advanced-artificial-intelligence/notebooks/`: `fine-tuning-classification`, `prompting`, `transformer-classification` | `corpus-c.txt`, `corpus-d.txt` |
| `advanced-artificial-intelligence/notebooks/transformer-language-model` | `corpus-d.txt` |
| `intelligent-data-processing/notebooks/anomaly-detection` | `support-center-new.csv` |
| `intelligent-data-processing/notebooks/classification-tree-breast-cancer` | `breast-cancer-wisconsin.csv` |
| `intelligent-data-processing/notebooks/hierarchical-clustering` | `us-arrests.csv` |
| `intelligent-data-processing/notebooks/naive-bayes-classifier` | `titanic.csv` |

The repository is public, so everything here can be read on GitHub.
