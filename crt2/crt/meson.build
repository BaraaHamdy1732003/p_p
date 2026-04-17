project('crt', 'c',
  version : '0.1',
  default_options : ['warning_level=3'])

cc = meson.get_compiler('c')

libm = cc.find_library('m')
libjpeg_dep = dependency('libjpeg')

executable('crt',
           'main.c',
           'renderer.c',
           'jpeg.c',
           'util.c',
           'sphere.c',
           'vec.c',
           dependencies: [libm, libjpeg_dep],
           c_args: ['-std=c23', '-O2', '-g'])
