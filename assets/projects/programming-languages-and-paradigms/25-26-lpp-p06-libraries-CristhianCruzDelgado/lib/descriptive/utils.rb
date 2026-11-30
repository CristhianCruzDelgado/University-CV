# frozen_string_literal: true

##
# Module that groups helper mathematical methods for the `Descriptive` gem.
#
# These methods are used internally by the statistical classes
# and perform basic operations such as running sums
# or square roots without depending directly on Enumerable.
#
# @example
#   Descriptive.sum([1, 2, 3, 4])       # => 10.0
#   Descriptive.square_root(9)         # => 3.0
#
module Descriptive
  ##
  # Computes the total sum of the elements of an array,
  #
  # Imperative implementation that walks the array by hand,
  # avoiding functional methods such as `Array#sum`.
  #
  # @param array [Array<Numeric>] set of numeric values to add up.
  # @return [Float] total sum of the elements.
  #
  # @example
  #   Descriptive.sum([1.0, 2.0, 3.0]) # => 6.0
  #
  def self.sum(array)
    sum = 0.0
    for v in array
      sum += v
    end
    sum
  end

  ##
  # Computes the square root of a number.
  #
  # This method wraps `Math.sqrt` to keep the API consistent
  # inside the `Descriptive` module.
  #
  # @param x [Numeric] number whose square root is wanted.
  # @return [Float] square root of `x`.
  #
  # @example
  #   Descriptive.square_root(16) # => 4.0
  #
  def self.square_root(x)
    Math.sqrt(x)
  end
end