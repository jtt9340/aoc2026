project(
    'aoc2026',
    'cpp',
    version: '0.1',
    meson_version: '>= 1.3.0',
    default_options: ['warning_level=3', 'cpp_std=c++23'],
)

catch2_proj = subproject('catch2', default_options: ['optimization=2'])
catch2_dep = catch2_proj.get_variable('catch2_with_main_dep')

num_days_implemented = 1
day_sources = []
foreach day : range(num_days_implemented)
    day_sources += files(f'days/day@day@.cpp')
endforeach

aoc_exe = executable(
    'aoc2026',
    sources: files(
        'aoc2026.cpp',
    ) + day_sources,
    install: true,
)

test_exe = executable(
    'aoc2026_tests',
    sources: day_sources,
    dependencies: [catch2_dep],
    cpp_args: ['-DCATCH_CONFIG_FAST_COMPILE', '-DTESTING'],
)

test(
    'unit_tests',
    test_exe,
    workdir: meson.current_source_dir()
)
