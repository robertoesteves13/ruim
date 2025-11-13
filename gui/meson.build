gui_include = include_directories('include')
gui_sources = files('window.c', 'main.c', 'renderer.c')

gui_deps = [
  dependency('xcb'),
  dependency('egl'),
  dependency('glesv2')
]

executable(
  'ruim',
  gui_sources,
  include_directories: gui_include,
  dependencies: gui_deps,
  install: true,
)
