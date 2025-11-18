# Usage
To run the program, first compile it using the `compile.sh` script. After compilation, you can execute a single trial by running `main.exe`, or specify a particular number of trials by running `main.exe <trial_size>`. For example, to compile the program, and run 30 trials, run:
```

./compile.sh
./out/main 30

```

# Execution time and performance
To evaluate the performance of both kernels, each version was executed using three vector sizes (220, 224, and 228 elements). For every vector size, thirty trials were conducted, and the average execution time was computed. The table below summarizes the resulting average execution times for each configuration.

| Vector sizes | x86-64 execution time | C execution time | Speedup |
| :----------- | :-------------------- | :--------------- | :------ |
| 2^20^        | 0.002633s             | 0.091133s        | 34.61x  |
| 2^24^        | 0.041033s             | 1.457367s        | 35.52x  |
| 2^28^        | 0.659367s             | 23.268267s       | 35.29x  |

Comparing the two kernels shows that the x86-64 version performs faster than the C version for all tested vector sizes. To assess how much faster the x86-64 version was, the speedup factor (C time / x86-64 time) was calculated. The x86-64 kernel consistently achieved around a 34x to 35x speedup across all three vector sizes. The consistent speedup values as input size increases show that the performance difference mainly stems from the efficiency of the implementations.

# Screenshot of program output with correctness check
![screenshot](https://github.com/Makoch1/lbyarch-mp2/blob/master/doc/Screenshot%20of%20program%20output.jpg?raw=true)

This screenshot shows the program’s outputs, specifically the first ten elements of the result vectors, for both the x86-64 and C implementations across the three vector sizes. Below these outputs is the correctness check (“The x86-64 kernel output is correct”), which verifies the results by comparing both vectors elementwise. The input vectors were initialized with the same values (x₁ and y₁ = 1, x₂ and y₂ = 2), ensuring consistent inputs for both implementations. As shown, all corresponding values match, and the program therefore deems the x86-64 output correct.

# Video
This ![video](https://drive.google.com/file/d/1aycAUAsD-nXd9kb59qyeaRYdfph6LcJx/view?usp=sharing) showcases the source code for the kernels and the main program, the compilation script, and the execution of the program.
