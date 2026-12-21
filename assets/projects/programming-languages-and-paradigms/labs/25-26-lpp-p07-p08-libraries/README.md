# Labs 7 and 8: a Ruby gem for descriptive statistics

Programming Languages and Paradigms, Universidad de La Laguna, 2025–2026.

A Ruby gem, `descriptive`, that computes descriptive statistics, packaged with Bundler, tested with Test::Unit and Guard, and documented with YARD.

## Layout

- `lib/`: the gem.
- `test/`: Test::Unit tests.
- `sig/`: RBS type signatures.
- `bin/`: `setup` and an interactive `console`.
- `descriptive.gemspec`, `Gemfile`, `Rakefile`, `Guardfile`: gem specification, dependencies, tasks and test watcher.
- `docs/p07-assignment.pdf`, `docs/p08-assignment.pdf`: statements, in Spanish.

## Build

Requires Ruby and Bundler. From this folder:

```shell
bin/setup   # installs the dependencies
```

## Run

```shell
bundle exec rake   # runs the tests
bin/console        # interactive prompt with the gem loaded
```
