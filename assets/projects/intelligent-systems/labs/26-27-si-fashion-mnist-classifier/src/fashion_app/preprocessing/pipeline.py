"""Preprocessing pipeline for input images."""

from dataclasses import dataclass
from typing import Union
import numpy as np
from PIL import Image, ImageOps
import cv2


@dataclass
class PreprocessingConfig:
    autocontrast_cutoff: float = 0.0
    bbox_threshold: int = 10
    pad_fill_value: int = 0
    interpolation_down: int = cv2.INTER_AREA
    interpolation_up: int = cv2.INTER_CUBIC


class PreprocessingPipeline:
    """Full preprocessing pipeline: image -> vector of 784 values in [0,1]."""

    def __init__(self, config: PreprocessingConfig | None = None):
        self.config = config or PreprocessingConfig()

    def process(self, image: Union[np.ndarray, Image.Image]) -> np.ndarray:
        """Processes an image: ndarray (H,W) or (H,W,C) or PIL -> (1, 784) float32 [0,1]."""
        if isinstance(image, Image.Image):
            image = np.array(image)

        if image.ndim == 3:
            image = self._to_grayscale(image)

        image = self._autocontrast(image)
        image = self._detect_and_invert_background(image)
        image = self._crop_to_bbox(image)
        image = self._pad_to_square(image)
        image = self._resize_to_28x28(image)
        image = self._normalize_0_1(image)
        image = self._flatten_784(image)

        return image

    def process_batch(self, images: list[Union[np.ndarray, Image.Image]]) -> np.ndarray:
        return np.vstack([self.process(img) for img in images])

    def _to_grayscale(self, image: np.ndarray) -> np.ndarray:
        if image.shape[2] == 4:
            image = cv2.cvtColor(image, cv2.COLOR_RGBA2GRAY)
        elif image.shape[2] == 3:
            image = cv2.cvtColor(image, cv2.COLOR_RGB2GRAY)
        return image

    def _autocontrast(self, image: np.ndarray) -> np.ndarray:
        cutoff = self.config.autocontrast_cutoff
        if cutoff > 0:
            low, high = np.percentile(image, (cutoff, 100 - cutoff))
        else:
            low, high = image.min(), image.max()
        if high > low:
            image = np.clip((image - low) * 255.0 / (high - low), 0, 255)
        return image.astype(np.uint8)

    def _detect_and_invert_background(self, image: np.ndarray) -> np.ndarray:
        if image.mean() > 127:
            image = 255 - image
        return image

    def _crop_to_bbox(self, image: np.ndarray) -> np.ndarray:
        threshold = self.config.bbox_threshold
        mask = image > threshold
        if not mask.any():
            return image
        rows = np.where(mask.any(axis=1))[0]
        cols = np.where(mask.any(axis=0))[0]
        return image[rows[0]:rows[-1]+1, cols[0]:cols[-1]+1]

    def _pad_to_square(self, image: np.ndarray) -> np.ndarray:
        h, w = image.shape
        size = max(h, w)
        padded = np.full((size, size), self.config.pad_fill_value, dtype=image.dtype)
        y_off = (size - h) // 2
        x_off = (size - w) // 2
        padded[y_off:y_off+h, x_off:x_off+w] = image
        return padded

    def _resize_to_28x28(self, image: np.ndarray) -> np.ndarray:
        h, w = image.shape
        if max(h, w) > 28:
            interp = self.config.interpolation_down
        else:
            interp = self.config.interpolation_up
        return cv2.resize(image, (28, 28), interpolation=interp)

    def _normalize_0_1(self, image: np.ndarray) -> np.ndarray:
        return (image.astype(np.float32) / 255.0)

    def _flatten_784(self, image: np.ndarray) -> np.ndarray:
        return image.reshape(1, -1)
