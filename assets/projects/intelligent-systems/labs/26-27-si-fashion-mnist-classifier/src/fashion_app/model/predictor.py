"""Prediction module: loads the model, preprocesses and predicts."""

from pathlib import Path
from dataclasses import dataclass
from typing import List
import numpy as np
import joblib
from PIL import Image

from fashion_app.config import (
    MODEL_PATH,
    METADATA_PATH,
    SAMPLES_PATH,
    CLASS_NAMES,
    IMAGE_SIZE,
    N_FEATURES,
    RANDOM_STATE,
)
from fashion_app.preprocessing.pipeline import PreprocessingPipeline


@dataclass
class TopKPrediction:
    class_name: str
    class_index: int
    probability: float


@dataclass
class PredictionResult:
    predicted_class: str
    predicted_index: int
    confidence: float
    probabilities: np.ndarray
    top_k: List[TopKPrediction]
    processed_image: np.ndarray


class FashionClassifier:
    """Fashion-MNIST clothing classifier with built-in preprocessing."""

    def __init__(self):
        self._model = None
        self._metadata = None
        self._preprocessor = PreprocessingPipeline()
        self._load_model()

    def _load_model(self):
        if not MODEL_PATH.exists():
            raise FileNotFoundError(
                f"Model not found in {MODEL_PATH}. "
                "Run the training notebook (notebooks/training.ipynb) "
                "to create fashion_model.joblib and metadata.json."
            )
        self._model = joblib.load(MODEL_PATH)

        import json
        with open(METADATA_PATH, "r") as f:
            self._metadata = json.load(f)

    def predict(self, image: Image.Image) -> PredictionResult:
        """Predicts the class of a PIL image."""
        processed = self._preprocessor.process(image)
        processed_28 = processed.reshape(28, 28)

        proba = self._model.predict_proba(processed)[0]
        pred_idx = int(np.argmax(proba))
        confidence = float(proba[pred_idx])

        top3_idx = np.argsort(proba)[-3:][::-1]
        top_k = [
            TopKPrediction(
                class_name=CLASS_NAMES[i],
                class_index=int(i),
                probability=float(proba[i]),
            )
            for i in top3_idx
        ]

        return PredictionResult(
            predicted_class=CLASS_NAMES[pred_idx],
            predicted_index=pred_idx,
            confidence=confidence,
            probabilities=proba,
            top_k=top_k,
            processed_image=processed_28,
        )

    def predict_random_sample(self) -> tuple[PredictionResult, Image.Image, int]:
        """Predicts a random test sample. Returns (result, original_image, true_label)."""
        import numpy as np
        data = np.load(SAMPLES_PATH)
        images = data["images"]
        labels = data["labels"]
        original_images = data["original_images"]

        idx = np.random.randint(0, len(images))
        img_array = original_images[idx]
        true_label = int(labels[idx])

        image = Image.fromarray(img_array, mode="L")
        result = self.predict(image)
        return result, image, true_label

    @property
    def model_type(self) -> str:
        return self._metadata.get("model_type", "Unknown") if self._metadata else "Unknown"

    @property
    def test_accuracy(self) -> float:
        return self._metadata.get("test_accuracy", 0.0) if self._metadata else 0.0
