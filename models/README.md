# Model Weights Directory

Large ONNX model weights are intentionally excluded from Git version control to keep the repository lightweight.

## Expected Model File

Place the exported YOLO ONNX weights at:

```text
models/yolo26n.onnx
```

## Exporting from Ultralytics

```bash
pip install ultralytics
yolo export model=yolo26n.pt format=onnx imgsz=640 simplify=True
```

Move the generated `.onnx` file into this `models/` directory before launching the application (with the Working Directory set to the repository root).
