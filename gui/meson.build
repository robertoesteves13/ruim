gui_include = include_directories('include', '../include')
gui_sources = files('window.c', 'main.c', 'renderer.c', 'renderer_gles.c')

gui_deps = [
  dependency('egl'),
  dependency('glesv2'),
  dependency('xcb')
]

executable(
  'ruim',
  gui_sources,
  include_directories: gui_include,
  dependencies: gui_deps,
  install: true,
)
