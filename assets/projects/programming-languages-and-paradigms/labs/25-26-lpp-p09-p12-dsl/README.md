# Labs 9 to 12: a domain-specific language for surgical services

Programming Languages and Paradigms, Universidad de La Laguna, 2025–2026.

A Ruby gem, `healthcare`, in four versions, one per lab. Each version extends the previous one and is developed test first with RSpec.

## Layout

- `version1-inheritance/`: lab 9, classes for the staff, the operating rooms and the surgical services, with inheritance.
- `version2-polymorphism/`: lab 10, polymorphism and comparison.
- `version3-functional-blocks/`: lab 11, functional programming with blocks and closures.
- `version4-metaprogramming/`: lab 12, a metaprogrammed DSL that builds surgical services with their operating rooms, equipment and staff.
- `docs/p09-p12-assignment.pdf`: statement of the four labs, in Spanish. Each version also holds the statement of its lab, `p<NN>-assignment.pdf`.

## Build

Requires Ruby and Bundler. From the folder of a version:

```shell
bundle install
```

## Run

From the folder of a version:

```shell
bundle exec rake   # runs every test with RSpec
bin/console        # interactive prompt with the gem loaded
```
