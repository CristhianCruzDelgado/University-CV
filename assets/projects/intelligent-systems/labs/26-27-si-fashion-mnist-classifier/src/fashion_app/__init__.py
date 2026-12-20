"""Fashion-MNIST Classifier - desktop application to classify clothing."""

from fashion_app.config import (
    RANDOM_STATE,
    IMAGE_SIZE,
    N_FEATURES,
    CLASS_NAMES,
    MODEL_PATH,
    METADATA_PATH,
    SAMPLES_PATH,
)
from fashion_app.model import FashionClassifier, PredictionResult, TopKPrediction
from fashion_app.preprocessing import PreprocessingPipeline, PreprocessingConfig
from fashion_app.gui import App, main

__version__ = "0.1.0"

__all__ = [
    "RANDOM_STATE",
    "IMAGE_SIZE",
    "N_FEATURES",
    "CLASS_NAMES",
    "MODEL_PATH",
    "METADATA_PATH",
    "SAMPLES_PATH",
    "FashionClassifier",
    "PredictionResult",
    "TopKPrediction",
    "PreprocessingPipeline",
    "PreprocessingConfig",
    "App",
    "main",
]
