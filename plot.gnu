# Output format
set terminal png size 900,600
set output "runtime_comparison.png"

# Titles and labels
set title "Matrix Multiplication Runtime Comparison- Amisha Pande(0772083)"
set xlabel "Number of Repetitions"
set ylabel "Execution Time (seconds)"

# Grid and legend
set grid
set key top left

# Plot both datasets
plot \
    "timing_10x10.dat" using 1:2 with linespoints lw 2 pt 7 title "10x10 Matrix", \
    "timing_3x4x2.dat" using 1:2 with linespoints lw 2 pt 5 title "3x4 x 4x2 Matrix"
