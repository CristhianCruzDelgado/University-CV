# frozen_string_literal: true

##
# Standard precision for comparing values in tests and calculations.
#
# It is used, for example, when comparing floating-point values in methods
# such as `assert_in_delta` during the unit tests.
#
# @example
#   assert_in_delta(2.45, result, Descriptive::DELTA)
#
# @return [Float] allowed margin of error.
#
module Descriptive
  DELTA = 0.001
end