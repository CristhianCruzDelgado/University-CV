# Lab 4.1: k-means clustering

Artificial Intelligence, Universidad de La Laguna, 2025–2026.

An introduction to machine learning with the Iris dataset, in two Jupyter notebooks, and a k-means implementation written from scratch.

## Layout

- `src/iris-classification-knn-decision-tree.ipynb`: supervised classification of Iris with k-nearest neighbors and decision trees, cross-validation to choose `k` and the maximum depth, and decision boundaries in 2D.
- `src/iris-prototype-clustering-k-means.ipynb`: prototype-based clustering of Iris with k-means, PCA to 2D, evaluation against the real classes, and the elbow and silhouette methods to choose the number of clusters. Its final task is the lab assignment.
- `docs/p04-1-report.pdf`: lab report, in Spanish. It implements `my_kmeans` from scratch, compares it with `KMeans` from scikit-learn and studies its sensitivity to initialization and to local minima.

## Run

Open the notebooks in Jupyter or Google Colab. They need Python 3 with `numpy`, `pandas`, `matplotlib` and `scikit-learn`.
