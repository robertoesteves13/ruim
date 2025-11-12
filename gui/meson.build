gui_include = include_directories('include')
gui_sources = files('window.c', 'main.c')

gui_deps = dependency('xcb')

executable(
  'ruim',
  gui_sources,
  include_directories: gui_include,
  dependencies: gui_deps,
  install: true,
)
