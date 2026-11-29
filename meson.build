project(
    'aoc2026',
    'cpp',
    version: '0.1',
    meson_version: '>= 1.3.0',
    default_options: ['warning_level=3', 'cpp_std=c++23'],
)

catch2_proj = subproject('catch2')
catch2_dep = catch2_proj.get_variable('catch2_dep')

dependencies = [catch2_dep]

exe = executable(
    'aoc2026',
    'aoc2026.cpp',
    install: true,
    dependencies: dependencies,
)

test('basic', exe)
