# frozen_string_literal: true

require_relative "lib/healthcare/version"

Gem::Specification.new do |spec|
  spec.name = "healthcare"
  spec.version = Healthcare::VERSION
  spec.authors = ["Cristhian Cruz"]
  spec.email = ["alu0101648293@ull.edu.es"]

  spec.add_development_dependency "rspec"
  spec.add_development_dependency "yard"
  spec.add_development_dependency "guard"
  spec.add_development_dependency "guard-bundler"
  spec.add_development_dependency "guard-rspec"

  spec.summary = "DSL gem for healthcare services."
  spec.description = "This gem offers surgical procedures for correcting deformities and defects, repairing injuries, and diagnosing and curing certain diseases."
  spec.homepage = "https://github.com/ULL-ESIT-LPP-2526/07-dsl-cristhian-cruz-alu0101648293.git"
  spec.required_ruby_version = ">= 2.6.0"

  spec.metadata["allowed_push_host"] = "..."

  spec.metadata["homepage_uri"] = spec.homepage
  spec.metadata["source_code_uri"] = "https://github.com/ULL-ESIT-LPP-2526/07-dsl-cristhian-cruz-alu0101648293.git"
  spec.metadata["changelog_uri"] = "https://github.com/ULL-ESIT-LPP-2526/07-dsl-cristhian-cruz-alu0101648293.git"

  spec.files = Dir.chdir(__dir__) do
    `git ls-files -z`.split("\x0").reject do |f|
      (File.expand_path(f) == __FILE__) ||
        f.start_with?(*%w[bin/ test/ spec/ features/ .git appveyor Gemfile])
    end
  end
  spec.bindir = "exe"
  spec.executables = spec.files.grep(%r{\Aexe/}) { |f| File.basename(f) }
  spec.require_paths = ["lib"]

end
