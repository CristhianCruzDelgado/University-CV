"""Tkinter interface of the Fashion-MNIST classifier."""

import tkinter as tk
from tkinter import ttk, filedialog, messagebox
from pathlib import Path
from typing import Optional
import numpy as np
from PIL import Image, ImageTk

from fashion_app.model.predictor import FashionClassifier, PredictionResult


class ImagePreview(ttk.Frame):
    """Widget that shows two images side by side: original and processed."""

    def __init__(self, parent):
        super().__init__(parent)
        self._photo_orig: Optional[ImageTk.PhotoImage] = None
        self._photo_proc: Optional[ImageTk.PhotoImage] = None

        ttk.Label(self, text="Original image", font=("TkDefaultFont", 10, "bold")).grid(row=0, column=0, pady=(0, 4))
        ttk.Label(self, text="Processed (28×28)", font=("TkDefaultFont", 10, "bold")).grid(row=0, column=1, pady=(0, 4))

        self.lbl_orig = ttk.Label(self, borderwidth=1, relief="sunken")
        self.lbl_orig.grid(row=1, column=0, padx=8, pady=(0, 8))

        self.lbl_proc = ttk.Label(self, borderwidth=1, relief="sunken")
        self.lbl_proc.grid(row=1, column=1, padx=8, pady=(0, 8))

        self.columnconfigure(0, weight=1)
        self.columnconfigure(1, weight=1)

    def set_images(self, original: Image.Image, processed_28: np.ndarray):
        import numpy as np

        # Original: scale to ~280px keeping the proportions
        orig_w, orig_h = original.size
        scale = 280 / max(orig_w, orig_h)
        new_w, new_h = int(orig_w * scale), int(orig_h * scale)
        orig_resized = original.resize((new_w, new_h), Image.Resampling.LANCZOS)

        # Processed: enlarge 28x28 to ~224px with NEAREST (no smoothing)
        proc_resized = Image.fromarray((processed_28 * 255).astype(np.uint8), mode="L")
        proc_resized = proc_resized.resize((224, 224), Image.Resampling.NEAREST)

        self._photo_orig = ImageTk.PhotoImage(orig_resized)
        self._photo_proc = ImageTk.PhotoImage(proc_resized)

        self.lbl_orig.configure(image=self._photo_orig)
        self.lbl_proc.configure(image=self._photo_proc)


class Top3Bars(ttk.Frame):
    """Widget that shows the top 3 predictions with progress bars."""

    def __init__(self, parent):
        super().__init__(parent)
        self.bars: list[ttk.Progressbar] = []
        self.labels: list[ttk.Label] = []
        self.pct_labels: list[ttk.Label] = []

        ttk.Label(self, text="Top 3 predictions", font=("TkDefaultFont", 10, "bold")).grid(
            row=0, column=0, columnspan=3, pady=(0, 8), sticky="w"
        )

        for i in range(3):
            lbl = ttk.Label(self, text="—", width=18, anchor="w")
            lbl.grid(row=i + 1, column=0, sticky="w", padx=(0, 8))

            bar = ttk.Progressbar(self, orient="horizontal", length=200, mode="determinate", maximum=100)
            bar.grid(row=i + 1, column=1, sticky="ew", padx=(0, 8))

            pct = ttk.Label(self, text="0.0%", width=7, anchor="e")
            pct.grid(row=i + 1, column=2, sticky="e")

            self.labels.append(lbl)
            self.bars.append(bar)
            self.pct_labels.append(pct)

        self.columnconfigure(1, weight=1)

    def set_predictions(self, top_k: list):
        for i, pred in enumerate(top_k):
            if i < 3:
                self.labels[i].configure(text=pred.class_name)
                self.bars[i]["value"] = pred.probability * 100
                self.pct_labels[i].configure(text=f"{pred.probability * 100:.1f}%")
        for i in range(len(top_k), 3):
            self.labels[i].configure(text="—")
            self.bars[i]["value"] = 0
            self.pct_labels[i].configure(text="0.0%")


class StatusBar(ttk.Frame):
    """Status bar at the bottom."""

    def __init__(self, parent):
        super().__init__(parent, relief="sunken", padding=(8, 4))
        self.label = ttk.Label(self, text="Ready", anchor="w")
        self.label.pack(fill="x")

    def set_message(self, msg: str):
        self.label.configure(text=msg)


class App(tk.Tk):
    """Main application of the Fashion-MNIST classifier."""

    def __init__(self):
        super().__init__()
        self.title("Clothing classifier — Fashion-MNIST")
        self.minsize(1150, 600)
        self.geometry("1200x650")

        try:
            self.classifier = FashionClassifier()
            model_info = f"{self.classifier.model_type} (test acc: {self.classifier.test_accuracy:.1%})"
        except Exception as e:
            messagebox.showerror(
                "Error loading the model",
                f"The model could not be loaded:\n{e}\n\n"
                "Run the training notebook:\n"
                "  jupyter notebook notebooks/training.ipynb\n"
                "or from a terminal:\n"
                "  python -m jupyter nbconvert --to notebook --execute notebooks/training.ipynb",
            )
            self.destroy()
            return

        self._build_ui()
        self._status.set_message(f"Model loaded: {model_info}")

    def _build_ui(self):
        # Main grid
        self.columnconfigure(0, weight=0)  # Left panel
        self.columnconfigure(1, weight=2)  # Center (images)
        self.columnconfigure(2, weight=1)  # Right panel
        self.rowconfigure(0, weight=1)
        self.rowconfigure(1, weight=0)  # Status bar

        # Left panel: buttons
        left = ttk.Frame(self, padding=12)
        left.grid(row=0, column=0, sticky="nsew", padx=(12, 6), pady=12)
        left.rowconfigure(0, weight=1)

        btn_load = ttk.Button(
            left,
            text="Open image…",
            command=self._on_load_image,
            width=20,
        )
        btn_load.grid(row=0, column=0, pady=8, sticky="ew")

        btn_random = ttk.Button(
            left,
            text="Random test\nsample",
            command=self._on_random_sample,
            width=20,
        )
        btn_random.grid(row=1, column=0, pady=8, sticky="ew")

        ttk.Separator(left, orient="horizontal").grid(row=2, column=0, sticky="ew", pady=12)

        # Model information
        info_frame = ttk.LabelFrame(left, text="Model information", padding=8)
        info_frame.grid(row=3, column=0, sticky="ew")
        ttk.Label(info_frame, text=f"Type: {self.classifier.model_type}").grid(row=0, column=0, sticky="w")
        ttk.Label(info_frame, text=f"Test accuracy: {self.classifier.test_accuracy:.1%}").grid(row=1, column=0, sticky="w")
        ttk.Label(info_frame, text=f"Classes: {len(self.classifier._metadata.get('class_names', []))}").grid(row=2, column=0, sticky="w")

        # Center: image views
        center = ttk.Frame(self, padding=12)
        center.grid(row=0, column=1, sticky="nsew", padx=6, pady=12)
        self.image_preview = ImagePreview(center)
        self.image_preview.pack(expand=True)

        # Right panel: results
        right = ttk.Frame(self, padding=12)
        right.grid(row=0, column=2, sticky="nsew", padx=(6, 12), pady=12)
        right.columnconfigure(0, weight=1)
        right.rowconfigure(1, weight=1)

        # Large predicted label
        self.lbl_prediction = ttk.Label(
            right,
            text="—",
            font=("TkDefaultFont", 16, "bold"),
            anchor="center",
            wraplength=280,
            justify="center",
        )
        self.lbl_prediction.grid(row=0, column=0, pady=(0, 8), sticky="ew")

        # Confidence
        self.lbl_confidence = ttk.Label(
            right,
            text="Confidence: —",
            font=("TkDefaultFont", 12),
            anchor="center",
        )
        self.lbl_confidence.grid(row=1, column=0, pady=(0, 16), sticky="ew")

        # Top-3
        self.top3 = Top3Bars(right)
        self.top3.grid(row=2, column=0, sticky="nsew")

        # Low confidence warning
        self.lbl_warning = ttk.Label(
            right,
            text="",
            font=("TkDefaultFont", 9, "italic"),
            foreground="orange",
            anchor="center",
            wraplength=280,
            justify="center",
        )
        self.lbl_warning.grid(row=3, column=0, pady=(12, 0), sticky="ew")

        # Status bar
        self._status = StatusBar(self)
        self._status.grid(row=1, column=0, columnspan=3, sticky="ew")

    def _on_load_image(self):
        filetypes = [
            ("Images", "*.png *.jpg *.jpeg *.bmp *.webp"),
            ("PNG", "*.png"),
            ("JPEG", "*.jpg *.jpeg"),
            ("BMP", "*.bmp"),
            ("WebP", "*.webp"),
            ("All", "*.*"),
        ]
        path = filedialog.askopenfilename(title="Select image", filetypes=filetypes)
        if not path:
            return

        try:
            self._status.set_message(f"Loading {Path(path).name}…")
            self.update_idletasks()

            image = Image.open(path)
            result = self.classifier.predict(image)
            self._show_result(result, image)
            self._status.set_message(f"Prediction done: {result.predicted_class}")

        except Exception as e:
            messagebox.showerror("Error processing the image", f"The image could not be processed:\n{e}")
            self._status.set_message("Error processing the image")

    def _on_random_sample(self):
        try:
            self._status.set_message("Loading a random test sample…")
            self.update_idletasks()

            result, original_image, true_label = self.classifier.predict_random_sample()
            self._show_result(result, original_image, true_label=true_label)

        except Exception as e:
            messagebox.showerror("Error", f"The sample could not be loaded:\n{e}")
            self._status.set_message("Error loading the sample")

    def _show_result(self, result: PredictionResult, original: Image.Image, true_label: Optional[int] = None):
        self.image_preview.set_images(original, result.processed_image)

        self.lbl_prediction.configure(text=result.predicted_class)

        conf_pct = result.confidence * 100
        self.lbl_confidence.configure(text=f"Confidence: {conf_pct:.1f}%")

        self.top3.set_predictions(result.top_k)

        if result.confidence < 0.5:
            self.lbl_warning.configure(text="⚠ Unreliable prediction (confidence < 50%)")
        else:
            self.lbl_warning.configure(text="")

        if true_label is not None:
            true_name = self.classifier._metadata["class_names"][true_label]
            match = "✓" if true_label == result.predicted_index else "✗"
            self._status.set_message(f"True: {true_name} — Predicted: {result.predicted_class} {match}")


def main():
    app = App()
    app.mainloop()


if __name__ == "__main__":
    main()
