# frozen_string_literal: true

module Descriptive
  ##
  # Class that represents a set of numeric data.
  #
  # It validates and converts the input to guarantee
  # that every value is numeric (Float).
  # If the input contains non-numeric values, an `ArgumentError` is raised.
  #
  # @example Create a valid data object
  #   data = Descriptive::Dataset.new([1, 2, 3, 4])
  #   data.numbers # => [1.0, 2.0, 3.0, 4.0]
  #
  # @example Create an empty object
  #   data = Descriptive::Dataset.new
  #   data.numbers # => []
  #
  class Dataset

    ##
    # Returns the numeric values stored in the object.
    # 
    # @return [Array<Float>] list of validated numbers.
    #
    attr_reader :numbers

    ##
    # Initializes a new data object.
    #
    # @param numbers [Array<Numeric>, nil] list of numbers or `nil`.
    # @raise [ArgumentError] if the input is not an Array or contains non-numeric values.
    #
    def initialize(numbers = [])
      @numbers = validate_and_convert(numbers)
    end

    ##
    # Converts the object to a text representation.
    #
    # @return [String] text representation of the set of numbers.
    #
    def to_s
      "#{@numbers}"
    end

    ##
    # Validates the input and converts its elements to Float.
    #
    # @param input [Array<Numeric>, nil] list of values to convert.
    # @return [Array<Float>] list of values converted to floating point.
    # @raise [ArgumentError] if the input is not an Array or contains non-numeric values.
    #
    # @example Valid input
    #   validate_and_convert([1, "2", 3.5]) # => [1.0, 2.0, 3.5]
    #
    # @example Invalid input
    #   validate_and_convert(["a", :b])
    #   # => ArgumentError: Non-numeric value found: "a"
    #
    def validate_and_convert(input)
      return [] if input.nil?

      raise ArgumentError, "The input must be an Array" unless input.is_a?(Array)

      input.map do |v|
        begin
          Float(v)
        rescue ArgumentError, TypeError
          raise ArgumentError, "Non-numeric value found: #{v.inspect}"
        end
      end
    end
  end   
end