# Project: classification of poetry and rap texts

Advanced Artificial Intelligence, Universidad de La Laguna, 2025–2026.

Classifiers that label a text as poetry or rap with three kinds of networks: PAD, recurrent and transformer.

## Layout

- `src/training.ipynb`: preprocessing, vocabulary, search for the hyperparameters, training and evaluation of the three networks.
- `src/classification.ipynb`: loads the trained networks and classifies a new corpus.
- `models/`: the three trained networks and the vocabulary they need.
- `data/classification-results.csv`: output for the evaluation corpus. Each row has the number of the text and the answer of the PAD, recurrent and transformer networks, `P` for poetry and `R` for rap.
- `docs/nlp-classification-assignment.pdf`: statement, in Spanish.

## Run

The notebooks are in Spanish. Their paths are relative to `src/`, so open them from that folder, or upload the whole project when you use Google Colab. They need PyTorch, spaCy and its model `es_core_news_sm`.

The corpora are not included. Save them in `data/` before you run the notebooks:

- `training.ipynb` reads `corpus-poetry-4000.txt` and `corpus-rap-4000.txt`, in UTF-16, and saves the networks and the vocabulary in `models/`.
- `classification.ipynb` reads `corpus-jueves.txt`, in UTF-8, and writes `classification-results.csv`.

Both overwrite the files of the original run that are in the repository.
