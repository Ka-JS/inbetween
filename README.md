# inbetween

Classical video frame interpolation in C++

WIP :)

## Build
    cmake -S . -B build -G Ninja
    cmake --build build

## Progress

- [x] Project setup, reading video
- [x] MSE / PSNR on luma
- [x] Load all frames as luma
- [x] Split into kept / dropped frames
- [x] Repeat baseline

**Test harness and baselines**
- [ ] PSNR for each guess vs the real frame
- [ ] Blend baseline
- [ ] Pick method from command line
- [ ] Timing per frame
- [ ] Results to CSV
- [ ] Difference image
- [ ] Test on my own 120 fps clip

**Later**
- Motion estimation (block matching)
- Better motion and fewer artifacts
- Using the video's own motion vectors
- Comparison with a neural method (RIFE)
- Speed improvements