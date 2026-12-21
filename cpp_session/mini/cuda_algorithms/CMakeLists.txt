add_executable(cuda_algorithms
    main.cpp
    black_scholes/BlackScholes.cu
    black_scholes/BlackScholes_gold.cpp
    convolution_separable/convolutionSeparable.cu
    convolution_separable/convolutionSeparable_gold.cpp
    histogram/histogram256.cu
    histogram/histogram64.cu
    histogram/histogram_gold.cpp
    matrix_multiplication/matrixMul.cu
    reduction/reduction.cpp
    reduction/reduction_kernel.cu
    scan/scan.cu
    scan/scan_gold.cpp
    sorting_networks/bitonicSort.cu
    sorting_networks/oddEvenMergeSort.cu
    sorting_networks/sortingNetworks_validate.cpp
)

target_include_directories(cuda_algorithms PRIVATE
    common
)

target_compile_options(cuda_algorithms PRIVATE
    "$<$<COMPILE_LANGUAGE:CUDA>:--extended-lambda>"
)

target_link_libraries(cuda_algorithms PRIVATE CUDA::cudart)

# Bilateral filter and nbody require OpenGL, FreeGLUT, and GLEW.
# Ray tracing and image processing require their missing headers and assets.
