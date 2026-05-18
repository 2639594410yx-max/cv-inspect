# Samples

Build and run the sample generator:

```bash
cmake -S . -B build
cmake --build build
./build/generate_sample samples
```

The generated images contain synthetic scratches, spots, edge chips, lighting
variation, and sensor noise so the detector can be demonstrated without private
industrial data.
