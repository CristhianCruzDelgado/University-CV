"""Central configuration of the fashion_app package."""

from pathlib import Path

RANDOM_STATE: int = 42
IMAGE_SIZE: int = 28
N_FEATURES: int = 784

CLASS_NAMES: list[str] = [
    "T-shirt/top",
    "Trouser",
    "Pullover",
    "Dress",
    "Coat",
    "Sandal",
    "Shirt",
    "Sneaker",
    "Bag",
    "Ankle boot",
]

_PACKAGE_ROOT = Path(__file__).resolve().parent.parent.parent
MODELS_DIR = _PACKAGE_ROOT / "models"
DATA_DIR = _PACKAGE_ROOT / "data"

MODEL_PATH = MODELS_DIR / "fashion_model.joblib"
METADATA_PATH = MODELS_DIR / "metadata.json"
SAMPLES_PATH = DATA_DIR / "samples" / "test_samples.npz"
