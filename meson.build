project(
  'ruim',
  'c',
  meson_version: '>= 1.3.0',
  version: '0.1',
  default_options: ['warning_level=3', 'c_std=c89'],
)

compile_args = []
if host_machine.system() == 'linux'
  compile_args += ['-D_GNU_SOURCE']
elif host_machine.system() == 'darwin'
  compile_args += ['-D_DARWIN_C_SOURCE']
elif host_machine.system() == 'windows'
  compile_args += ['-D_WIN32_WINNT=0x0601']
endif

add_global_arguments(compile_args, language: ['c'])
add_global_arguments('-ggdb', language : 'c')

ui_include = include_directories('include')

subdir('compiler')
subdir('gui')
