# Lab: Fashion-MNIST classifier built with Kilo Code

Intelligent Systems, Universidad de La Laguna, 2026–2027.

A desktop application that recognizes the type of garment in an image. It was the lab on coding agents: the application was made with the agent Kilo Code, from a plan to the working program.

The final model is a random forest with 300 trees, trained with the 60,000 images of Fashion-MNIST. It reaches an accuracy of 0.8778 on the 10,000 test images, against 0.1 for a baseline that always predicts the same class.

## Layout

- `main.py`: entry point of the application.
- `src/fashion_app/preprocessing/`: turns any image into the format of Fashion-MNIST: gray scale, contrast, dark background, crop, square padding and 28×28 pixels.
- `src/fashion_app/model/`: loads the model and returns the three most likely classes.
- `src/fashion_app/gui/`: Tkinter window with the original image, the processed one and the predictions.
- `notebooks/training.ipynb`: comparison of four models, search for the hyperparameters, training and evaluation. Its outputs come from the original run, so the titles of the figures are in Spanish.
- `models/metadata.json`: metrics and hyperparameters of the model.
- `data/samples/test_samples.npz`: 200 test images for the demo.

## Run

Requires Python 3.10 or later, with Tkinter.

```bash
python3 -m venv .venv
source .venv/bin/activate
pip install -e ".[dev]"
```

The trained model is not in the repository because of its size, 67 MB. The notebook downloads the dataset, trains the model and saves it in `models/`:

```bash
jupyter nbconvert --to notebook --execute --inplace notebooks/training.ipynb
```

Then open the application:

```bash
python3 main.py
```
