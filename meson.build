project(
  'rfc2',
  'c',
  version: '1.0.0',
  default_options: [
    'c_std=c11',
    'warning_level=2',
  ],
)

inc = include_directories('include')

librfc2_sources = [
  'src/message.c',
  'src/host.c',
  'src/imp.c',
  'src/network.c',
]

librfc2 = static_library(
  'rfc2',
  librfc2_sources,
  include_directories: inc,
)

executable(
  'rfc2-demo',
  'src/main.c',
  include_directories: inc,
  link_with: librfc2,
)

subdir('tests')
