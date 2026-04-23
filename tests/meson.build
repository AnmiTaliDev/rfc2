test_cases = [
  'test_message',
  'test_host',
  'test_network',
]

foreach t : test_cases
  exe = executable(
    t,
    t + '.c',
    include_directories: inc,
    link_with: librfc2,
  )
  test(t, exe)
endforeach
