# frozen_string_literal: true

require_relative "descriptive/constants"
require_relative "descriptive/data"
require_relative "descriptive/statistics"
require_relative "descriptive/utils"
require_relative "descriptive/version"

##
# Main module of the `Descriptive` namespace.
# 
# It holds classes and methods for basic statistical calculations
# and mathematical utilities. It also defines global configuration constants,
# such as the version and the numeric precision.
#
# @example Create a custom error
#   raise Descriptive::Error, "An error occurred in the calculations"
#
module Descriptive
  ##
  # Base class for the custom errors of the gem.
  #
  # @example
  #   raise Descriptive::Error, "Invalid data"
  #
  class Error < StandardError; end
  # Your code goes here...
end
