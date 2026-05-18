# Evaluation Dataset Format

Place images in a directory and write annotations as CSV:

```text
image,type,x,y,w,h
sample_1.png,scratch,79,124,774,64
sample_1.png,spot,443,241,75,59
sample_1.png,edge_chip,0,413,63,75
```

Run:

```bash
./build/evaluate_defects --images samples --annotations evaluation/sample_annotations.csv --iou 0.35
```

The evaluator reports true positives, false positives, false negatives,
precision, recall, and F1 score.
