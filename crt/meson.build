# Define the project
project('crt', 'c',
        version : '0.1',
        default_options : ['warning_level=3'])

# Compiler configuration
cc = meson.get_compiler('c')

# Check for OpenMP
openmp_dep = cc.find_library('omp', required: false)
if not openmp_dep.found()
    message('OpenMP not found, disabling parallelization')
else
    message('OpenMP found, enabling parallelization')
endif

# Libraries and dependencies
libm = cc.find_library('m')
libjpeg_dep = dependency('libjpeg', required: true)

# Set up the executable target
executable('crt',
           'main.c',
           'renderer.c',
           'jpeg.c',
           'util.c',
           'sphere.c',
           'vec.c',
           dependencies: [libm, libjpeg_dep],
           c_args: ['-std=c23', '-O2', '-g'],
           link_with: openmp_dep)
